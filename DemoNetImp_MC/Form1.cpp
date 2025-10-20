#include "stdafx.h"
#include "Form1.h"

using namespace DemoNetImp_MC;

using namespace System::Text;

Form1::Form1(void)
{
	InitializeComponent();
	//
	//TODO: Add the constructor code here
	//
	if(this->DesignMode == false){
		_mFunc = gcnew Form1Func(this);
	}
}

System::Void Form1::Btn_Bind_Click(System::Object^  sender, System::EventArgs^  e)
{
	String^ ipBind =IPAddr_Bind->Value;
	Int32   portBind = ItInput_BindPort->Value;

	if(_mFunc->BindIPAndPort(ipBind,portBind) != 0){
		MessageBox::Show("BindIPAndPort Failed . ");
	}
	return ;
}
System::Void Form1::Btn_SetRemoteAddr_Click(System::Object^  sender, System::EventArgs^  e)
{
	String^ ipRemoter =IPAddr_Recv->Value;
	Int32   portRemoter = ItInput_RecvPort->Value;

	if(_mFunc->SetRemoteIPAndPort(ipRemoter,portRemoter) != 0){
		MessageBox::Show("SetRemoteIPAndPort Failed . ");
	}
	return ;
}
System::Void Form1::Btn_JoinMCast_Click(System::Object^  sender, System::EventArgs^  e)
{
	String^ ipRemoter =IPAddr_Recv->Value;
	Int32   portRemoter = ItInput_RecvPort->Value;

	if(_mFunc->JoinMCastGroup(ipRemoter,portRemoter) != 0){
		MessageBox::Show("JoinMCastGroup Failed . ");
	}
	return ;
}
System::Void Form1::Btn_StartRecv_Click(System::Object^  sender, System::EventArgs^  e)
{
	if(_mFunc->StartRecv() != 0){
		MessageBox::Show("StartRecv Failed . ");
	}
}
System::Void Form1::Btn_StopRecv_Click(System::Object^  sender, System::EventArgs^  e)
{
	if(_mFunc->StopRecv() != 0){
		MessageBox::Show("StopRecv Failed . ");
	}
}
System::Void Form1::Btn_ClearRecv_Click(System::Object^  sender, System::EventArgs^  e)
{
	TB_Recv->Clear();
}
System::Void Form1::Btn_SendUDP_Click(System::Object^  sender, System::EventArgs^  e)
{
	String^ sendStr = TB_Send->Text;
	array<Byte>^  sendArray = Encoding::ASCII->GetBytes(sendStr);
	if(_mFunc->AsyncSendUDPData(sendArray)){
		MessageBox::Show("SendUDPData Failed . ");
	}

}
System::Void Form1::Btn_SendMCast_Click(System::Object^  sender, System::EventArgs^  e)
{
	String^ sendStr = TB_Send->Text;
	array<Byte>^  sendArray = Encoding::ASCII->GetBytes(sendStr);
	if(_mFunc->AsyncSendMCastData(sendArray)){
		MessageBox::Show("SendMCastData Failed . ");
	}
}
System::Void Form1::btn_SendCBack_Click(System::Object^  sender, System::EventArgs^  e)
{
	_mFunc->bSendCback = !_mFunc->bSendCback;
	if(_mFunc->bSendCback){
		btn_SendCBack->Text = "取消发送回调";
	}else{
		btn_SendCBack->Text = "启用发送回调";
	}
}

void  Form1::DisplayRecvString(String^  recvStr)
{
	if(this->InvokeRequired){
		UpdateStringPara_Delg^ delg  = gcnew UpdateStringPara_Delg(this,&Form1::DisplayRecvString);
		this->Invoke(delg,gcnew array<String^>{recvStr});
	}else{
		TB_Recv->AppendText(recvStr);
	}
}