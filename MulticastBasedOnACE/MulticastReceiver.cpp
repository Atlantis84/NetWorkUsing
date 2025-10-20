#include "MulticastReceiver.h"

MulticastReceiver::MulticastReceiver():dgram_(),reader_()
{
}

int MulticastReceiver::open()
{
	// 1. 创建组播套接字并加入组
	ACE_INET_Addr multicast_addr(PORT, MULTICAST_GROUP);
	if (dgram_.join(multicast_addr) == -1) {
		ACE_ERROR_RETURN((LM_ERROR, "Failed to join multicast group\n"), -1);
	}

	// 2. 初始化异步读操作
	reader_.open(*this, dgram_.get_handle());
	return start_read();
}

int MulticastReceiver::start_read()
{
	ACE_Message_Block *mb = new ACE_Message_Block(1024); // 接收缓冲区
	ACE_INET_Addr remote_addr;

	size_t unused = 0;
	if (this->reader_.recv(mb, unused, 0) == -1) {
		mb->release();
		ACE_ERROR_RETURN((LM_ERROR, ACE_TEXT("(%t) Read Error, %p\n")), -1);
	}
	// 3. 发起异步读操作
	return 0;
}

void MulticastReceiver::handle_read_dgram(const ACE_Asynch_Read_Dgram::Result & result)
{
	if (!result.success()) {
		ACE_ERROR((LM_ERROR, "Read failed\n"));
		return;
	}

	ACE_INET_Addr remote_addr;
	result.remote_address(remote_addr);
	std::cout << "远程发送端的地址为:" << remote_addr.get_host_addr() << std::endl;
	std::cout << "远程发送端的端口为:" << remote_addr.get_port_number() << std::endl;
	ACE_Message_Block* mb = result.message_block();
	// 输出接收到的数据
	if (mb)
	{
		std::cout << "Received: " << mb->rd_ptr() << std::endl;
		mb->release(); // 释放消息块
	}
	
	start_read(); // 继续下一次接收
}
