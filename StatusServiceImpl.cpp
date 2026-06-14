#include "StatusServiceImpl.h"
#include "ConfigMgr.h"
#include "Const.h"
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/random_generator.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <climits>

std::string generate_unique_string() {
	// 创建UUID对象
	boost::uuids::uuid uuid = boost::uuids::random_generator()();

	// 将UUID转换为字符串
	std::string unique_string = to_string(uuid);

	return unique_string;
}

Status StatusServiceImpl::getChatServer(ServerContext* context, const GetChatServerReq* request, GetChatServerRes* reply)
{
	std::string prefix("llfc status server has received :  ");
	const auto& server = getChatServer();
	reply->set_host(server.host);
	reply->set_port(server.port);
	reply->set_error(ErrorCodes::Success);
	reply->set_token(generate_unique_string());
	insertToken(request->uid(), reply->token());
	return Status::OK;
}

StatusServiceImpl::StatusServiceImpl()
{
	auto& cfg = ConfigMgr::getInstance();
	ChatServer server;
	server.port = cfg["ChatServer1"]["port"];
	server.host = cfg["ChatServer1"]["host"];
	server.con_count = 0;
	server.name = cfg["ChatServer1"]["name"];
	_servers[server.name] = server;

	server.port = cfg["ChatServer2"]["port"];
	server.host = cfg["ChatServer2"]["host"];
	server.name = cfg["ChatServer2"]["name"];
	server.con_count = 0;
	_servers[server.name] = server;

}

ChatServer StatusServiceImpl::getChatServer() {
	std::lock_guard<std::mutex> guard(_server_mtx);
	auto minServer = _servers.begin()->second;

	for (const auto& server : _servers) {
		if (server.second.con_count < minServer.con_count) {
			minServer = server.second;
		}
		
	}

	return minServer;
}

Status StatusServiceImpl::login(ServerContext* context, const LoginReq* request, LoginRes* reply)
{
	auto uid = request->uid();
	auto token = request->token();
	std::lock_guard<std::mutex> locker(m_token_mtx);
	auto iter = m_tokens.find(uid);
	if (iter == m_tokens.end()) {
		reply->set_error(ErrorCodes::UidInvalid);
		return Status::OK;
	}
	if (iter->second != token) {
		reply->set_error(ErrorCodes::TokenInvalid);
		return Status::OK;
	}
	reply->set_error(ErrorCodes::Success);
	reply->set_uid(uid);
	reply->set_token(token);
	return Status::OK;
}

void StatusServiceImpl::insertToken(int uid, std::string token)
{
	std::lock_guard<std::mutex> locker(m_token_mtx);
	m_tokens[uid] = token;
}

