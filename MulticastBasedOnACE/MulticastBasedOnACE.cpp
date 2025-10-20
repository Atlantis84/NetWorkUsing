// MulticastBasedOnACE.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include "MulticastSender.h"
#include "MulticastReceiver.h"
#include <thread>
#include <ace/Init_ACE.h>
int main(int argc, char* argv[])
{
	ACE::init();

	//receiver
	std::shared_ptr<MulticastReceiver> re_ptr = std::make_shared<MulticastReceiver>();
	std::function<void()> startRead = std::bind(&MulticastReceiver::open, re_ptr);
	std::thread thr1(startRead);
	thr1.join();

	//sender
	std::shared_ptr<MulticastSender> ms_ptr = std::make_shared<MulticastSender>();
	std::function<void()> runFunc = std::bind(&MulticastSender::run_server, ms_ptr);
	std::thread thr(runFunc);
	thr.detach();

	char a;
等待输入:std::cin >> a;
	if (a == 'a')
	{
		ms_ptr->start_write();
		goto 等待输入;
	}

	ACE::fini();
	return 1;
}
