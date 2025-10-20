#pragma once
#include <ace/Connector.h>
#include <ace/SOCK_Connector.h>
#include <ace/Reactor.h>
#include <ace/Log_Msg.h>
typedef void(*scanner_call_back)(const char* data);
class ClientHandler :public ACE_Event_Handler
{
public:
	ClientHandler();
	
	void set_call_back(scanner_call_back scb) { scanner_call_back_ptr = scb; set_call_back_sign = true; }
	int connect(const char* ip, u_short port);

	int handle_input(ACE_HANDLE fd) override;
	ACE_HANDLE get_handle() const override;

	ssize_t send_data_to_server(const char* data);
private:
	ACE_SOCK_Stream peer_;
	scanner_call_back scanner_call_back_ptr;

	bool set_call_back_sign;
};

