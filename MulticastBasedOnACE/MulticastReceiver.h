#pragma once
#include <ace/Proactor.h>
#include <ace/Asynch_IO.h>
#include <ace/SOCK_Dgram_Mcast.h>
#include <ace/INET_Addr.h>
#include <iostream>
#include <ace/Message_Block.h>
class MulticastReceiver :public ACE_Handler
{
public:
	MulticastReceiver();

	int open();
	int start_read();
	virtual void handle_read_dgram(const ACE_Asynch_Read_Dgram::Result &result);
private:
	const char* MULTICAST_GROUP = "239.255.0.1";
	const u_short PORT = 12345;

	ACE_SOCK_Dgram_Mcast dgram_;
	ACE_Asynch_Read_Dgram reader_;
};

