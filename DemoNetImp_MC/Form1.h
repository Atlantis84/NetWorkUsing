#pragma once

#include "Form1Func.h"

namespace DemoNetImp_MC {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	delegate void UpdateStringPara_Delg(String^ upStr);
	/// <summary>
	/// Summary for Form1
	/// </summary>
	public ref class Form1 : public System::Windows::Forms::Form
	{
	public:
		Form1(void);

		void  DisplayRecvString(String^  recvStr);

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~Form1()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::GroupBox^  groupBox1;
	private: DevComponents::DotNetBar::ButtonX^  Btn_Bind;
	private: DevComponents::Editors::IntegerInput^  ItInput_BindPort;

	protected: 


	private: System::Windows::Forms::Label^  label2;
	private: DevComponents::Editors::IpAddressInput^  IPAddr_Bind;

	private: System::Windows::Forms::Label^  label1;
	private: DevComponents::DotNetBar::ButtonX^  Btn_JoinMCast;

	private: DevComponents::DotNetBar::ButtonX^  Btn_SetRemoteAddr;
	private: DevComponents::Editors::IntegerInput^  ItInput_RecvPort;



	private: System::Windows::Forms::Label^  label3;
	private: DevComponents::Editors::IpAddressInput^  IPAddr_Recv;

	private: System::Windows::Forms::Label^  label4;
	private: DevComponents::DotNetBar::ButtonX^  Btn_StartRecv;

	private: DevComponents::DotNetBar::ButtonX^  Btn_StopRecv;

	private: System::Windows::Forms::GroupBox^  groupBox2;
	private: DevComponents::DotNetBar::ButtonX^  Btn_SendMCast;

	private: DevComponents::DotNetBar::ButtonX^  Btn_SendUDP;
	private: System::Windows::Forms::TextBox^  TB_Send;


	private: System::Windows::Forms::GroupBox^  groupBox3;
	private: System::Windows::Forms::TextBox^  TB_Recv;
	private: DevComponents::DotNetBar::ButtonX^  Btn_ClearRecv;



	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;
	private: DevComponents::DotNetBar::ButtonX^  btn_SendCBack;
			 Form1Func^   _mFunc;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->groupBox1 = (gcnew System::Windows::Forms::GroupBox());
			this->Btn_JoinMCast = (gcnew DevComponents::DotNetBar::ButtonX());
			this->Btn_SetRemoteAddr = (gcnew DevComponents::DotNetBar::ButtonX());
			this->ItInput_RecvPort = (gcnew DevComponents::Editors::IntegerInput());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->IPAddr_Recv = (gcnew DevComponents::Editors::IpAddressInput());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->Btn_Bind = (gcnew DevComponents::DotNetBar::ButtonX());
			this->ItInput_BindPort = (gcnew DevComponents::Editors::IntegerInput());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->IPAddr_Bind = (gcnew DevComponents::Editors::IpAddressInput());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->Btn_StartRecv = (gcnew DevComponents::DotNetBar::ButtonX());
			this->Btn_StopRecv = (gcnew DevComponents::DotNetBar::ButtonX());
			this->groupBox2 = (gcnew System::Windows::Forms::GroupBox());
			this->Btn_SendMCast = (gcnew DevComponents::DotNetBar::ButtonX());
			this->Btn_SendUDP = (gcnew DevComponents::DotNetBar::ButtonX());
			this->TB_Send = (gcnew System::Windows::Forms::TextBox());
			this->groupBox3 = (gcnew System::Windows::Forms::GroupBox());
			this->TB_Recv = (gcnew System::Windows::Forms::TextBox());
			this->Btn_ClearRecv = (gcnew DevComponents::DotNetBar::ButtonX());
			this->btn_SendCBack = (gcnew DevComponents::DotNetBar::ButtonX());
			this->groupBox1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^  >(this->ItInput_RecvPort))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^  >(this->IPAddr_Recv))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^  >(this->ItInput_BindPort))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^  >(this->IPAddr_Bind))->BeginInit();
			this->groupBox2->SuspendLayout();
			this->groupBox3->SuspendLayout();
			this->SuspendLayout();
			// 
			// groupBox1
			// 
			this->groupBox1->Controls->Add(this->Btn_JoinMCast);
			this->groupBox1->Controls->Add(this->Btn_SetRemoteAddr);
			this->groupBox1->Controls->Add(this->ItInput_RecvPort);
			this->groupBox1->Controls->Add(this->label3);
			this->groupBox1->Controls->Add(this->IPAddr_Recv);
			this->groupBox1->Controls->Add(this->label4);
			this->groupBox1->Controls->Add(this->Btn_Bind);
			this->groupBox1->Controls->Add(this->ItInput_BindPort);
			this->groupBox1->Controls->Add(this->label2);
			this->groupBox1->Controls->Add(this->IPAddr_Bind);
			this->groupBox1->Controls->Add(this->label1);
			this->groupBox1->Location = System::Drawing::Point(12, 12);
			this->groupBox1->Name = L"groupBox1";
			this->groupBox1->Size = System::Drawing::Size(276, 243);
			this->groupBox1->TabIndex = 0;
			this->groupBox1->TabStop = false;
			this->groupBox1->Text = L"参数设置";
			// 
			// Btn_JoinMCast
			// 
			this->Btn_JoinMCast->AccessibleRole = System::Windows::Forms::AccessibleRole::PushButton;
			this->Btn_JoinMCast->ColorTable = DevComponents::DotNetBar::eButtonColor::BlueOrb;
			this->Btn_JoinMCast->Location = System::Drawing::Point(160, 200);
			this->Btn_JoinMCast->Name = L"Btn_JoinMCast";
			this->Btn_JoinMCast->Size = System::Drawing::Size(101, 29);
			this->Btn_JoinMCast->Style = DevComponents::DotNetBar::eDotNetBarStyle::StyleManagerControlled;
			this->Btn_JoinMCast->TabIndex = 10;
			this->Btn_JoinMCast->Text = L"加入组播地址";
			this->Btn_JoinMCast->Click += gcnew System::EventHandler(this, &Form1::Btn_JoinMCast_Click);
			// 
			// Btn_SetRemoteAddr
			// 
			this->Btn_SetRemoteAddr->AccessibleRole = System::Windows::Forms::AccessibleRole::PushButton;
			this->Btn_SetRemoteAddr->ColorTable = DevComponents::DotNetBar::eButtonColor::BlueOrb;
			this->Btn_SetRemoteAddr->Location = System::Drawing::Point(30, 200);
			this->Btn_SetRemoteAddr->Name = L"Btn_SetRemoteAddr";
			this->Btn_SetRemoteAddr->Size = System::Drawing::Size(101, 29);
			this->Btn_SetRemoteAddr->Style = DevComponents::DotNetBar::eDotNetBarStyle::StyleManagerControlled;
			this->Btn_SetRemoteAddr->TabIndex = 9;
			this->Btn_SetRemoteAddr->Text = L"设置接收地址";
			this->Btn_SetRemoteAddr->Click += gcnew System::EventHandler(this, &Form1::Btn_SetRemoteAddr_Click);
			// 
			// ItInput_RecvPort
			// 
			// 
			// 
			// 
			this->ItInput_RecvPort->BackgroundStyle->Class = L"DateTimeInputBackground";
			this->ItInput_RecvPort->BackgroundStyle->CornerType = DevComponents::DotNetBar::eCornerType::Square;
			this->ItInput_RecvPort->ButtonFreeText->Shortcut = DevComponents::DotNetBar::eShortcut::F2;
			this->ItInput_RecvPort->Location = System::Drawing::Point(101, 162);
			this->ItInput_RecvPort->Name = L"ItInput_RecvPort";
			this->ItInput_RecvPort->ShowUpDown = true;
			this->ItInput_RecvPort->Size = System::Drawing::Size(160, 23);
			this->ItInput_RecvPort->TabIndex = 8;
			// 
			// label3
			// 
			this->label3->Location = System::Drawing::Point(16, 162);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(79, 23);
			this->label3->TabIndex = 7;
			this->label3->Text = L"远程端口";
			this->label3->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
			// 
			// IPAddr_Recv
			// 
			this->IPAddr_Recv->AutoOverwrite = true;
			// 
			// 
			// 
			this->IPAddr_Recv->BackgroundStyle->Class = L"DateTimeInputBackground";
			this->IPAddr_Recv->BackgroundStyle->CornerType = DevComponents::DotNetBar::eCornerType::Square;
			this->IPAddr_Recv->ButtonFreeText->Shortcut = DevComponents::DotNetBar::eShortcut::F2;
			this->IPAddr_Recv->ButtonFreeText->Visible = true;
			this->IPAddr_Recv->Location = System::Drawing::Point(101, 129);
			this->IPAddr_Recv->Name = L"IPAddr_Recv";
			this->IPAddr_Recv->Size = System::Drawing::Size(160, 23);
			this->IPAddr_Recv->Style = DevComponents::DotNetBar::eDotNetBarStyle::StyleManagerControlled;
			this->IPAddr_Recv->TabIndex = 6;
			// 
			// label4
			// 
			this->label4->Location = System::Drawing::Point(16, 129);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(79, 23);
			this->label4->TabIndex = 5;
			this->label4->Text = L"远程地址";
			this->label4->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
			// 
			// Btn_Bind
			// 
			this->Btn_Bind->AccessibleRole = System::Windows::Forms::AccessibleRole::PushButton;
			this->Btn_Bind->ColorTable = DevComponents::DotNetBar::eButtonColor::BlueOrb;
			this->Btn_Bind->Location = System::Drawing::Point(74, 87);
			this->Btn_Bind->Name = L"Btn_Bind";
			this->Btn_Bind->Size = System::Drawing::Size(75, 29);
			this->Btn_Bind->Style = DevComponents::DotNetBar::eDotNetBarStyle::StyleManagerControlled;
			this->Btn_Bind->TabIndex = 4;
			this->Btn_Bind->Text = L"绑定";
			this->Btn_Bind->Click += gcnew System::EventHandler(this, &Form1::Btn_Bind_Click);
			// 
			// ItInput_BindPort
			// 
			// 
			// 
			// 
			this->ItInput_BindPort->BackgroundStyle->Class = L"DateTimeInputBackground";
			this->ItInput_BindPort->BackgroundStyle->CornerType = DevComponents::DotNetBar::eCornerType::Square;
			this->ItInput_BindPort->ButtonFreeText->Shortcut = DevComponents::DotNetBar::eShortcut::F2;
			this->ItInput_BindPort->Location = System::Drawing::Point(101, 61);
			this->ItInput_BindPort->Name = L"ItInput_BindPort";
			this->ItInput_BindPort->ShowUpDown = true;
			this->ItInput_BindPort->Size = System::Drawing::Size(160, 23);
			this->ItInput_BindPort->TabIndex = 3;
			// 
			// label2
			// 
			this->label2->Location = System::Drawing::Point(16, 61);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(79, 23);
			this->label2->TabIndex = 2;
			this->label2->Text = L"绑定端口";
			this->label2->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
			// 
			// IPAddr_Bind
			// 
			this->IPAddr_Bind->AutoOverwrite = true;
			// 
			// 
			// 
			this->IPAddr_Bind->BackgroundStyle->CornerType = DevComponents::DotNetBar::eCornerType::Square;
			this->IPAddr_Bind->ButtonFreeText->Shortcut = DevComponents::DotNetBar::eShortcut::F2;
			this->IPAddr_Bind->ButtonFreeText->Visible = true;
			this->IPAddr_Bind->Location = System::Drawing::Point(101, 28);
			this->IPAddr_Bind->Name = L"IPAddr_Bind";
			this->IPAddr_Bind->Size = System::Drawing::Size(160, 23);
			this->IPAddr_Bind->Style = DevComponents::DotNetBar::eDotNetBarStyle::StyleManagerControlled;
			this->IPAddr_Bind->TabIndex = 1;
			// 
			// label1
			// 
			this->label1->Location = System::Drawing::Point(16, 28);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(79, 23);
			this->label1->TabIndex = 0;
			this->label1->Text = L"绑定地址";
			this->label1->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
			// 
			// Btn_StartRecv
			// 
			this->Btn_StartRecv->AccessibleRole = System::Windows::Forms::AccessibleRole::PushButton;
			this->Btn_StartRecv->ColorTable = DevComponents::DotNetBar::eButtonColor::BlueOrb;
			this->Btn_StartRecv->Location = System::Drawing::Point(42, 261);
			this->Btn_StartRecv->Name = L"Btn_StartRecv";
			this->Btn_StartRecv->Size = System::Drawing::Size(83, 29);
			this->Btn_StartRecv->Style = DevComponents::DotNetBar::eDotNetBarStyle::StyleManagerControlled;
			this->Btn_StartRecv->TabIndex = 5;
			this->Btn_StartRecv->Text = L"开始接收";
			this->Btn_StartRecv->Click += gcnew System::EventHandler(this, &Form1::Btn_StartRecv_Click);
			// 
			// Btn_StopRecv
			// 
			this->Btn_StopRecv->AccessibleRole = System::Windows::Forms::AccessibleRole::PushButton;
			this->Btn_StopRecv->ColorTable = DevComponents::DotNetBar::eButtonColor::BlueOrb;
			this->Btn_StopRecv->Location = System::Drawing::Point(190, 261);
			this->Btn_StopRecv->Name = L"Btn_StopRecv";
			this->Btn_StopRecv->Size = System::Drawing::Size(83, 29);
			this->Btn_StopRecv->Style = DevComponents::DotNetBar::eDotNetBarStyle::StyleManagerControlled;
			this->Btn_StopRecv->TabIndex = 6;
			this->Btn_StopRecv->Text = L"停止接收";
			this->Btn_StopRecv->Click += gcnew System::EventHandler(this, &Form1::Btn_StopRecv_Click);
			// 
			// groupBox2
			// 
			this->groupBox2->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) 
				| System::Windows::Forms::AnchorStyles::Right));
			this->groupBox2->Controls->Add(this->Btn_SendMCast);
			this->groupBox2->Controls->Add(this->Btn_SendUDP);
			this->groupBox2->Controls->Add(this->TB_Send);
			this->groupBox2->Location = System::Drawing::Point(294, 12);
			this->groupBox2->Name = L"groupBox2";
			this->groupBox2->Size = System::Drawing::Size(524, 127);
			this->groupBox2->TabIndex = 7;
			this->groupBox2->TabStop = false;
			this->groupBox2->Text = L"发送数据";
			// 
			// Btn_SendMCast
			// 
			this->Btn_SendMCast->AccessibleRole = System::Windows::Forms::AccessibleRole::PushButton;
			this->Btn_SendMCast->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->Btn_SendMCast->ColorTable = DevComponents::DotNetBar::eButtonColor::BlueOrb;
			this->Btn_SendMCast->Location = System::Drawing::Point(429, 71);
			this->Btn_SendMCast->Name = L"Btn_SendMCast";
			this->Btn_SendMCast->Size = System::Drawing::Size(83, 29);
			this->Btn_SendMCast->Style = DevComponents::DotNetBar::eDotNetBarStyle::StyleManagerControlled;
			this->Btn_SendMCast->TabIndex = 7;
			this->Btn_SendMCast->Text = L"发送组播";
			this->Btn_SendMCast->Click += gcnew System::EventHandler(this, &Form1::Btn_SendMCast_Click);
			// 
			// Btn_SendUDP
			// 
			this->Btn_SendUDP->AccessibleRole = System::Windows::Forms::AccessibleRole::PushButton;
			this->Btn_SendUDP->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->Btn_SendUDP->ColorTable = DevComponents::DotNetBar::eButtonColor::BlueOrb;
			this->Btn_SendUDP->Location = System::Drawing::Point(429, 32);
			this->Btn_SendUDP->Name = L"Btn_SendUDP";
			this->Btn_SendUDP->Size = System::Drawing::Size(83, 29);
			this->Btn_SendUDP->Style = DevComponents::DotNetBar::eDotNetBarStyle::StyleManagerControlled;
			this->Btn_SendUDP->TabIndex = 7;
			this->Btn_SendUDP->Text = L"发送UDP";
			this->Btn_SendUDP->Click += gcnew System::EventHandler(this, &Form1::Btn_SendUDP_Click);
			// 
			// TB_Send
			// 
			this->TB_Send->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) 
				| System::Windows::Forms::AnchorStyles::Right));
			this->TB_Send->Location = System::Drawing::Point(15, 18);
			this->TB_Send->Multiline = true;
			this->TB_Send->Name = L"TB_Send";
			this->TB_Send->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
			this->TB_Send->Size = System::Drawing::Size(408, 103);
			this->TB_Send->TabIndex = 0;
			// 
			// groupBox3
			// 
			this->groupBox3->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) 
				| System::Windows::Forms::AnchorStyles::Left) 
				| System::Windows::Forms::AnchorStyles::Right));
			this->groupBox3->Controls->Add(this->TB_Recv);
			this->groupBox3->Location = System::Drawing::Point(294, 145);
			this->groupBox3->Name = L"groupBox3";
			this->groupBox3->Size = System::Drawing::Size(524, 304);
			this->groupBox3->TabIndex = 8;
			this->groupBox3->TabStop = false;
			this->groupBox3->Text = L"接收数据";
			// 
			// TB_Recv
			// 
			this->TB_Recv->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) 
				| System::Windows::Forms::AnchorStyles::Left) 
				| System::Windows::Forms::AnchorStyles::Right));
			this->TB_Recv->Location = System::Drawing::Point(15, 20);
			this->TB_Recv->Multiline = true;
			this->TB_Recv->Name = L"TB_Recv";
			this->TB_Recv->ReadOnly = true;
			this->TB_Recv->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
			this->TB_Recv->Size = System::Drawing::Size(497, 278);
			this->TB_Recv->TabIndex = 0;
			// 
			// Btn_ClearRecv
			// 
			this->Btn_ClearRecv->AccessibleRole = System::Windows::Forms::AccessibleRole::PushButton;
			this->Btn_ClearRecv->ColorTable = DevComponents::DotNetBar::eButtonColor::BlueOrb;
			this->Btn_ClearRecv->Location = System::Drawing::Point(190, 327);
			this->Btn_ClearRecv->Name = L"Btn_ClearRecv";
			this->Btn_ClearRecv->Size = System::Drawing::Size(83, 29);
			this->Btn_ClearRecv->Style = DevComponents::DotNetBar::eDotNetBarStyle::StyleManagerControlled;
			this->Btn_ClearRecv->TabIndex = 9;
			this->Btn_ClearRecv->Text = L"清除";
			this->Btn_ClearRecv->Click += gcnew System::EventHandler(this, &Form1::Btn_ClearRecv_Click);
			// 
			// btn_SendCBack
			// 
			this->btn_SendCBack->AccessibleRole = System::Windows::Forms::AccessibleRole::PushButton;
			this->btn_SendCBack->ColorTable = DevComponents::DotNetBar::eButtonColor::BlueOrb;
			this->btn_SendCBack->Location = System::Drawing::Point(162, 375);
			this->btn_SendCBack->Name = L"btn_SendCBack";
			this->btn_SendCBack->Size = System::Drawing::Size(111, 29);
			this->btn_SendCBack->Style = DevComponents::DotNetBar::eDotNetBarStyle::StyleManagerControlled;
			this->btn_SendCBack->TabIndex = 10;
			this->btn_SendCBack->Text = L"启动发送回调";
			this->btn_SendCBack->Click += gcnew System::EventHandler(this, &Form1::btn_SendCBack_Click);
			// 
			// Form1
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(7, 14);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::DarkSeaGreen;
			this->ClientSize = System::Drawing::Size(825, 452);
			this->Controls->Add(this->btn_SendCBack);
			this->Controls->Add(this->Btn_ClearRecv);
			this->Controls->Add(this->groupBox3);
			this->Controls->Add(this->groupBox2);
			this->Controls->Add(this->Btn_StopRecv);
			this->Controls->Add(this->Btn_StartRecv);
			this->Controls->Add(this->groupBox1);
			this->Font = (gcnew System::Drawing::Font(L"SimSun", 10.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, 
				static_cast<System::Byte>(134)));
			this->MinimumSize = System::Drawing::Size(565, 424);
			this->Name = L"Form1";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L".Net UDPClient 演示Demo";
			this->groupBox1->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^  >(this->ItInput_RecvPort))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^  >(this->IPAddr_Recv))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^  >(this->ItInput_BindPort))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^  >(this->IPAddr_Bind))->EndInit();
			this->groupBox2->ResumeLayout(false);
			this->groupBox2->PerformLayout();
			this->groupBox3->ResumeLayout(false);
			this->groupBox3->PerformLayout();
			this->ResumeLayout(false);

		}
#pragma endregion
	private: System::Void Btn_Bind_Click(System::Object^  sender, System::EventArgs^  e);
	private: System::Void Btn_SetRemoteAddr_Click(System::Object^  sender, System::EventArgs^  e);
	private: System::Void Btn_JoinMCast_Click(System::Object^  sender, System::EventArgs^  e);
	private: System::Void Btn_StartRecv_Click(System::Object^  sender, System::EventArgs^  e);
	private: System::Void Btn_StopRecv_Click(System::Object^  sender, System::EventArgs^  e);
	private: System::Void Btn_ClearRecv_Click(System::Object^  sender, System::EventArgs^  e);
	private: System::Void Btn_SendUDP_Click(System::Object^  sender, System::EventArgs^  e);
	private: System::Void Btn_SendMCast_Click(System::Object^  sender, System::EventArgs^  e);
	private: System::Void btn_SendCBack_Click(System::Object^  sender, System::EventArgs^  e);
}; //end form1
}

