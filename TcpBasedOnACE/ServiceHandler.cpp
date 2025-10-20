#include "ServiceHandler.h"

ServiceHandler::ServiceHandler():peer_(nullptr)
{
}

int ServiceHandler::open(void *)
{
	ACE_DEBUG((LM_INFO, ACE_TEXT("New client connected\n")));
	// 注册读事件
	return reactor()->register_handler(
		this, ACE_Event_Handler::READ_MASK);
}

int ServiceHandler::handle_input(ACE_HANDLE fd)
{
	char buffer[1024];
	ssize_t bytes = peer_.recv(buffer, sizeof(buffer) - 1);

	if (bytes <= 0) {
		reactor()->remove_handler(this, ACE_Event_Handler::ALL_EVENTS_MASK);
		delete this; // 自销毁
		return -1;
	}

	buffer[bytes] = '\0';
	ACE_DEBUG((LM_INFO, ACE_TEXT("Received: %s\n"), buffer));
	return 0;
}

ACE_HANDLE ServiceHandler::get_handle() const
{
	return peer_.get_handle();
}
