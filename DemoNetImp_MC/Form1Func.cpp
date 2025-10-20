#include "StdAfx.h"
#include "Form1Func.h"
#include "Form1.h"

using namespace DemoNetImp_MC;
using namespace System::Text;

Form1Func::Form1Func(Form^ mform)
{
	_mainForm = mform;
	_bRecv = false;
}
Form1Func::~Form1Func()
{
	if(_UdpClient != nullptr){
		_UdpClient->Close();
		delete _UdpClient;
	}
}
bool Form1Func::InitUDPClient()
{
	if(_UdpClient != nullptr)
		return true;
	try{
		if(_bindEP != nullptr){
			_UdpClient = gcnew UdpClient(_bindEP);
		}else{
			_UdpClient = gcnew UdpClient;
		}
	}catch(Exception^ e){
		return false;
	}
	return true;
}

int Form1Func::BindIPAndPort(String^ bindIP,Int32 bindPort)
{
	_BindPort = bindPort;
	_BindIP = bindIP;

	try{
		IPAddress^ tmpIP;
		if(_BindIP != nullptr){
			if(IPAddress::TryParse(bindIP,tmpIP) == false){
				return -2;
			}else{
				tmpIP = IPAddress::Parse(bindIP);
			}
			if(_BindIP !=nullptr)
				delete _BindIP;

			_bindEP = gcnew IPEndPoint(tmpIP,bindPort);
		}else{
			if(_BindIP !=nullptr)
				delete _BindIP;

			_bindEP = gcnew IPEndPoint(IPAddress::Any,bindPort);
		}
	}catch(Exception^ e){
		return -1;
	}
	return 0;
}
int Form1Func::SetRemoteIPAndPort(String^ remoteStr,Int32 remotePort)
{
	try{
		IPAddress^ tmpIP;
		if(IPAddress::TryParse(remoteStr,tmpIP) == false){
			return -2;
		}else{
			tmpIP = IPAddress::Parse(remoteStr);
		}
		if(_destEP != nullptr){
			delete _destEP;
		}
		_destEP = gcnew IPEndPoint(tmpIP,remotePort);
	}catch(Exception^ e){
		return -1;
	}
	return 0;
}
int Form1Func::JoinMCastGroup(String^ groupStr,Int32 groupPort)
{
	if(_UdpClient == nullptr){ //在没有绑定地址前加入组播，只能发送不能接收组播信息。
		_UdpClient = gcnew UdpClient;
	}
	try{
		IPAddress^ tmpIP;
		if(IPAddress::TryParse(groupStr,tmpIP) == false){
			return -2;
		}else{
			tmpIP = IPAddress::Parse(groupStr);
		}
		_UdpClient->JoinMulticastGroup(tmpIP);

		SetRemoteIPAndPort(groupStr,groupPort);  //用于发送时的目标地址
	}catch(Exception^ e){
		return -1;
	}
	_bJoin = true;
	return 0;
}
void Form1Func::RecvCallBackProc(IPEndPoint^ remoteAddr,array<Byte>^ recvBuf)
{
	String^ addrStr = remoteAddr->ToString();

	String^ recvStr = Encoding::ASCII->GetString(recvBuf);

	Form1^  mform = (Form1^)_mainForm;
	mform->DisplayRecvString(addrStr + " "+recvStr +"\r\n");
}

void Form1Func::RecvCallBack(IAsyncResult^ asyncResult)
{
	IPEndPoint^  remoteEP;

	Form1Func^ func = (Form1Func^)asyncResult->AsyncState;
	array<Byte>^ recvBuf = func->_UdpClient->EndReceive(asyncResult,remoteEP);

	if(func->_bRecv){
		func->_UdpClient->BeginReceive(gcnew AsyncCallback(RecvCallBack),func);
		func->RecvCallBackProc(remoteEP,recvBuf);
	}
	return ;
}

int Form1Func::StartRecv()
{
	if(_BindPort == 0){
		return -2;
	}
	if(	this->InitUDPClient() == false){
		return -3;
	}
	try{
		_bRecv = true;
		_UdpClient->BeginReceive(gcnew AsyncCallback(RecvCallBack),this);
	}catch(Exception^ e){
		return -1;
	}
	return 0;
}
int Form1Func::StopRecv()
{
	try{
		_bRecv = false;

		_UdpClient->Close();
		delete _UdpClient;
		_UdpClient = nullptr;

	}catch(Exception^ e){
		return -1;
	}
	return 0;
}

void Form1Func::SendCallback(IAsyncResult^ asyncResult)
{
	Form1Func^ func = (Form1Func^)asyncResult->AsyncState;
	bool bComplete = asyncResult->IsCompleted;
	func->_UdpClient->EndSend(asyncResult);
	
	if(func->bSendCback ==false){
		return ;
	}
	func->SendCallBackProc(bComplete);
}
void Form1Func::SendCallBackProc(bool  bComplete)
{
	Form1^  mform = (Form1^)_mainForm;

	if(bComplete){
		mform->DisplayRecvString("发送成功\r\n");
	}else{
		mform->DisplayRecvString("发送失败\r\n");
	}
	return ;
}

int Form1Func::AsyncSendUDPData(array<Byte>^ sendbuf)
{
	if(_destEP == nullptr){
		return -2;
	}
	if(	this->InitUDPClient() == false){
		return -3;
	}
	try{
		_UdpClient->Connect(_destEP);
		_UdpClient->BeginSend(sendbuf,sendbuf->Length, gcnew AsyncCallback(SendCallback),this);
	}catch(Exception^ e){
		return -1;
	}
	return 0;
}
int Form1Func::AsyncSendMCastData(array<Byte>^ sendbuf)
{
	if(_bJoin == false){
		return -1;
	}
	return AsyncSendUDPData(sendbuf);
}

int Form1Func::SendUDPData(array<Byte>^ sendbuf)
{
	if(_destEP == nullptr){
		return -2;
	}
	if(	this->InitUDPClient() == false){
		return -3;
	}
	try{
		_UdpClient->Send(sendbuf,sendbuf->Length,_destEP);
	}catch(Exception^ e){
		return -1;
	}
	return 0;
}
int Form1Func::SendMCastData(array<Byte>^ sendbuf)
{
	if(_bJoin == false){
		return -1;
	}
	return SendUDPData(sendbuf);
}