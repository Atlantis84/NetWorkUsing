#include "MulticastSender.h"
#include <memory>
#include <iostream>
#include <ace/ACE.h>
MulticastSender::MulticastSender():dgram_(),writer_()
{
}

int MulticastSender::open()
{
	// 1. 创建 UDP 套接字
	ACE_INET_Addr local_addr(60000);
	if (dgram_.open(local_addr) == -1) {
		ACE_ERROR_RETURN((LM_ERROR, "Failed to open socket\n"), -1);
	}

	// 2. 设置组播 TTL
	if (dgram_.set_option(IPPROTO_IP, IP_MULTICAST_TTL, (void*)(&TTL), sizeof(TTL)) == -1) {
		ACE_ERROR_RETURN((LM_ERROR, "Failed to set TTL\n"), -1);
	}

	// 3. 初始化异步写操作
	writer_.open(*this, dgram_.get_handle());
	return start_write();
}

int MulticastSender::start_write()
{
	ACE_INET_Addr multicast_addr(PORT, MULTICAST_GROUP);
	char ms[] = "Hello Multicast via Proactor!";
	ACE_Message_Block *mb = create_message(ms);

	// 4. 发起异步写操作
	size_t bytes = strlen(ms);
	return writer_.send(mb, bytes, 0,multicast_addr);
}

void MulticastSender::run_server()
{
	this->open();
	ACE_Proactor::instance()->proactor_run_event_loop();
}

void MulticastSender::handle_write_stream(const ACE_Asynch_Write_Dgram::Result & result)
{
	if (!result.success()) {
		ACE_ERROR((LM_ERROR, "Write failed\n"));
		return;
	}
	std::cout << "Message sent asynchronously" << std::endl;

	ACE_Message_Block* mb = result.message_block();
	if(mb)
		mb->release(); // 释放消息块
	ACE_OS::sleep(1); // 每秒发送一次
	start_write();    // 继续下一次发送
}

ACE_Message_Block * MulticastSender::create_message(char * data)
{
	ACE_Message_Block *mb = new ACE_Message_Block(ACE_OS::strlen(data) + 1);
	mb->copy(data);
	return mb;
}
