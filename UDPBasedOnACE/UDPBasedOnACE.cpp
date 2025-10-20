// UDPBasedOnACE.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//
#include <SDKDDKVer.h>

#include <ace/OS.h>
#define WIN32_LEAN_AND_MEAN
#include <iostream>
#include <utility>
#include <thread>
#include <chrono>
#include <atomic>
#include <ace/SOCK_DGRAM.h>
#include <ace/INET_Addr.h>

#include <ace/Log_Msg.h>
#include <ace/Init_ACE.h>

#include <ace/Task_T.h>
#include <ace/Synch.h>

#include "AsyncUDPServer.h"
#include <ace/SOCK_Stream.h>

//based on synch
void udp_server_base_on_synch()
{
	// 1. 绑定服务端地址（端口 8080）
	ACE_INET_Addr server_addr(8080);
	ACE_SOCK_DGRAM sock;
	if (sock.open(server_addr) == -1) {
		std::cerr << "Server: Bind failed" << std::endl;
		return;
	}

	ACE_DEBUG((LM_INFO, "Server: Listening on port 8080...\n"));

	// 2. 接收数据报
	char buffer[4096];
	ACE_INET_Addr client_addr;
	ssize_t bytes_received;

	while ((bytes_received = sock.recv(buffer, sizeof(buffer), client_addr)) > 0) {
		buffer[bytes_received] = '\0';
		ACE_DEBUG((LM_INFO, "Server: Received from %s:%d: %s\n",
			client_addr.get_host_name(), client_addr.get_port_number(), buffer));
	}

	sock.close();
}

int udp_send_client(char a)
{
	// 定义服务端地址（IP 127.0.0.1，端口 8080）
	ACE_INET_Addr server_addr(8080, "127.0.0.1");
	ACE_INET_Addr local_addr(8089);
	// 创建套接字并发送数据
	ACE_SOCK_DGRAM sock(local_addr);

	const char* message = "123";
	ssize_t bytes_sent = sock.send(message, ACE_OS::strlen(message) + 1, server_addr);

	if (bytes_sent == -1) {
		std::cerr << "Client: Send failed,last error is:" << ACE_OS::last_error() << std::endl;
		return -1;
	}

	ACE_DEBUG((LM_INFO, "Client: Sent %d bytes to %s:%d\n", bytes_sent, server_addr.get_host_name(), server_addr.get_port_number()));

	sock.close();
}
//based on synch
//////////////////////////////////////////////////
//base on async
int run_server()
{
	ACE::init();
	ACE_Reactor reactor;

	// 创建 UDP 套接字并绑定端口
	ACE_INET_Addr server_addr(5000);
	ACE_SOCK_Dgram sock;

	if (sock.open(server_addr) == -1) {
		ACE_ERROR((LM_ERROR, "绑定失败: %p\n", ACE_OS::last_error()));
		return 1;
	}

	// 注册事件处理器
	AsyncUDPServer handler(sock);
	reactor.register_handler(sock.get_handle(),&handler, ACE_Event_Handler::READ_MASK);

	ACE_DEBUG((LM_DEBUG, "异步 UDP 服务器已启动，监听端口 5000...\n"));
	reactor.run_reactor_event_loop();  // 启动事件循环

	sock.close();
	ACE::fini();
	return 1;
}

ACE_INET_Addr server_addr(5000, "127.0.0.1");
AsyncUDPClient client(server_addr);
void run_client()
{
	ACE_SOCK_Dgram sock;
	client.init_env(sock);
	client.start();
}
//base on async

int main(int argc, char* argv[])
{
	/*同步通信
	std::thread tr(udp_server_base_on_synch);
	tr.detach();
	Sleep(100);
	char a;
	std::cout << "waiting for input:" << std::endl;
等待输入:	std::cin >> a;
	if (a == 'a')
	{
		udp_send_client(a);
		goto 等待输入;
	}
	同步通信*/
	

	//异步通信
	std::thread tr(run_server);
	tr.detach();

	std::thread tr1(run_client);
	tr1.detach();

	Sleep(100);
	std::cout << "waiting for input:" << std::endl;
	char a;
等待输入:	std::cin >> a;
	if (a == 'a')
	{
		client.send_data("7788990000000000000000000000000");
		goto 等待输入;
	}
	//异步通信
	return 0;
}
