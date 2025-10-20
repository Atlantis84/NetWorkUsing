#pragma once
#include <ace/Acceptor.h>
#include <ace/SOCK_Acceptor.h>
#include <ace/Reactor.h>
#include <ace/Log_Msg.h>
#include <ace/Init_ACE.h>
class ServiceHandler :public ACE_Event_Handler
{
public:
	ServiceHandler();
	typedef ACE_SOCK_Stream stream_type;

	// 必须实现的接口
	stream_type& peer() { return peer_; }

	int open(void* = 0);

	int handle_input(ACE_HANDLE fd) override;

	ACE_HANDLE get_handle() const override;

	int close(u_long flags = 0) {
		ACE_UNUSED_ARG(flags);
		ACE_DEBUG((LM_INFO, ACE_TEXT("Connection closing...\n")));

		// 关闭socket并移除事件监听
		peer_.close();
		reactor()->remove_handler(
			this,
			ACE_Event_Handler::ALL_EVENTS_MASK | ACE_Event_Handler::DONT_CALL
		);
		return 0;
	}

private:
	ACE_SOCK_Stream peer_;
};

