#include "AsyncUDPServer.h"
#include <iostream>
AsyncUDPServer::AsyncUDPServer(ACE_SOCK_Dgram& sock):sock_(sock)
{
}

int AsyncUDPServer::handle_input(ACE_HANDLE fd)
{
	char buffer[4096];
	ACE_INET_Addr client_addr;
	ssize_t bytes = sock_.recv(buffer, sizeof(buffer),client_addr);  // 异步接收
	
	if (bytes > 0) {
		ACE_DEBUG((LM_DEBUG, "收到来自客户端 %s:%d 的数据: %s\n",
			client_addr.get_host_addr(),
			client_addr.get_port_number(),
			buffer));
		// 异步回显（非必须）
		sock_.send(buffer, bytes, client_addr);
	}
	else
		std::cout << ACE_OS::last_error();
	return 0;
}

AsyncUDPClient::AsyncUDPClient(ACE_INET_Addr server_addr) : server_addr_(server_addr)
{
}

int AsyncUDPClient::init_env(ACE_SOCK_Dgram sock)
{
	sock_ = sock;
	ACE_INET_Addr server_addr(6000);
	if (sock_.open(server_addr) == -1) {  // 绑定随机端口
		ACE_ERROR((LM_ERROR, "客户端套接字初始化失败\n"));
		return -1;
	}
}

void AsyncUDPClient::send_data(const char * data)
{
	sock_.send(data, ACE_OS::strlen(data),server_addr_);
}

void AsyncUDPClient::start()
{
	reactor.register_handler(sock_.get_handle(),this, ACE_Event_Handler::READ_MASK);
	reactor.run_reactor_event_loop();
	sock_.close();
}

int AsyncUDPClient::handle_input(ACE_HANDLE fd)
{
	char buffer[4096];
	ACE_INET_Addr sender_addr;
	ssize_t bytes = sock_.recv(buffer, sizeof(buffer),sender_addr);
	if (bytes > 0) {
		ACE_DEBUG((LM_DEBUG, "收到服务器%s:%d响应: %s\n",
			sender_addr.get_host_name(),sender_addr.get_port_number(),
			buffer));
	}
	else
		std::cout << ACE_OS::last_error();
	return 0;
}
