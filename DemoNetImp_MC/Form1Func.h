#pragma once

namespace DemoNetImp_MC{

using namespace	System;
using namespace	System::Windows::Forms;

using namespace System::Net;
using namespace System::Net::Sockets;

ref class Form1Func
{
private:
	Form^   _mainForm;

	bool    _bJoin,_bRecv;
	
	UdpClient^  _UdpClient;
	IPEndPoint^ _destEP;
	IPEndPoint^ _bindEP;

	String^   _BindIP;
	Int32     _BindPort;

	void  SendCallBackProc(bool  bComplete);
	void  RecvCallBackProc(IPEndPoint^ remoteAddr,array<Byte>^ recvBuf);

	static void SendCallback(IAsyncResult^ asyncResult);
	static void RecvCallBack(IAsyncResult^ asyncResult);

	bool  InitUDPClient();

public:
	Form1Func(Form^  mForm);
	~Form1Func();

	int  BindIPAndPort(String^ bindIP,Int32 bindPort);
	int  SetRemoteIPAndPort(String^ remoteStr,Int32 remotePort);
	int  JoinMCastGroup(String^ groupStr,Int32 groupPort);

	int  StartRecv();
	int  StopRecv();

	int  AsyncSendUDPData(array<Byte>^ sendbuf);
	int  AsyncSendMCastData(array<Byte>^ sendbuf);

	int  SendUDPData(array<Byte>^ sendbuf);
	int  SendMCastData(array<Byte>^ sendbuf);


	bool bSendCback;   //异步发送是否回调
};

}