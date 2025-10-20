#pragma once
#include <ace/Event_Handler.h>
#include <ace/Reactor.h>
#include <ace/SOCK_Dgram.h>
#include <ace/INET_Addr.h>
#include <ace/Log_Msg.h>
#include <ace/OS.h>
class AsyncUDPServer :public ACE_Event_Handler
{
public:
	AsyncUDPServer(ACE_SOCK_Dgram& sock);

protected:
	virtual int handle_input(ACE_HANDLE fd);

private:
	ACE_SOCK_Dgram& sock_;
};

class AsyncUDPClient : public ACE_Event_Handler 
{
public:
	AsyncUDPClient(ACE_INET_Addr server_addr);

	int init_env(ACE_SOCK_Dgram sock);
	void send_data(const char* data);
	void start();
protected:

	virtual int handle_input(ACE_HANDLE fd);
private:
	ACE_SOCK_Dgram sock_;
	ACE_INET_Addr server_addr_;
	ACE_Reactor reactor;
};
