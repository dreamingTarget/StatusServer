#pragma once
#include <grpcpp/grpcpp.h>
#include "message.grpc.pb.h"
#include <mutex>

using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
using grpc::Status;
using message::GetChatServerReq;
using message::GetChatServerRes;
using message::LoginReq;
using message::LoginRes;
using message::StatusService;

class  ChatServer {
public:
	std::string host;
	std::string port;
	std::string name;
	int con_count;
};

class StatusServiceImpl final : public StatusService::Service
{
public:
	StatusServiceImpl();
	Status getChatServer(ServerContext* context, const GetChatServerReq* request,
		GetChatServerRes* reply) override;
	Status login(ServerContext* context, const LoginReq* request,
		LoginRes* reply) override;
private:
	void insertToken(int uid, std::string token);
	ChatServer getChatServer();
	std::unordered_map<std::string, ChatServer> m_servers;
	std::mutex m_server_mtx;
	//std::unordered_map<int, std::string> m_tokens;
	//std::mutex m_token_mtx;

};

