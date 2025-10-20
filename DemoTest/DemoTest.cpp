// DemoTest.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include "NetProcImp.h"
#include "UDPNetImp.h"
#include "CDemoNetProcImp.h"

CDemoNetProcImp *         _MyProc;
ATLANTIS::CMCastNetImp  *_mcastImp;
int main()
{
	ATLANTIS::InitNetBroadCast();
	_mcastImp = new ATLANTIS::CMCastNetImp;

	_MyProc = new CDemoNetProcImp();
	_mcastImp->AddNetProcImp(_MyProc);

	_mcastImp->SetBindIPAndPort("224.100.200.123", 60000);
	_mcastImp->JoinMCastGroup("224.100.200.123", 60000);
	_mcastImp->AddNetProcImp(_MyProc);
	_mcastImp->StartRecvData();
	//system("pause");
	char a;
等待输入:	std::cin >> a;
	if (a == 'a')
	{
		_mcastImp->SendMsgData("123456", 6);
		goto 等待输入;
	}
		
	ATLANTIS::FinalNetBroadcast();
}
