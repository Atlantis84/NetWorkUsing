#pragma once
#include <ace/Connector.h>
#include <ace/SOCK_Connector.h>
#include <ace/Reactor.h>
#include <ace/Log_Msg.h>
#include "ConfigInfo.h"

class ClientHandler :public ACE_Event_Handler
{
public:
	ClientHandler(Device_Type dt);
	int connect(const char* ip, u_short port);

	int handle_input(ACE_HANDLE fd) override;
	ACE_HANDLE get_handle() const override;

	ssize_t send_data_to_server(const char* data);

private:
	ACE_SOCK_Stream peer_;
	Device_Type m_pDeviceType;
};

