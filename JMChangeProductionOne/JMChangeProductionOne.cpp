// JMChangeProductionOne.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include <thread>
#include "GDataFactory.h"
using namespace std;
int main(int argc, char* argv[])
{
	GDataFactory::get_instance()->init_network_environment();
	std::this_thread::sleep_for(std::chrono::milliseconds(2000));

	while (1)
	{
		cout << "***************************等待输入消息***************************" << endl;
		std::this_thread::sleep_for(std::chrono::milliseconds(5000));
	}
}