#pragma once
#include <ace/Proactor.h>
#include <ace/Asynch_IO.h>
#include <ace/SOCK_Dgram.h>
#include <ace/INET_Addr.h>
#include <ace/Message_Block.h>
class MulticastSender :public ACE_Handler
{
public:
	MulticastSender();

	int open();
	int start_write();
	void run_server();
	virtual void handle_write_stream(const ACE_Asynch_Write_Dgram::Result &result);
private:
	ACE_Message_Block* create_message(char* data);

	const char* MULTICAST_GROUP = "239.255.0.1";
	const u_short PORT = 12345;
	const int TTL = 1;

	ACE_SOCK_Dgram dgram_;
	ACE_Asynch_Write_Dgram writer_;
};

