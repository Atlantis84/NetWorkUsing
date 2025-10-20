// MainDlg.cpp : implementation of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"

#include "MainDlg.h"

int CMyNetProc::ProcRecvData(const char *pRemoteIP,unsigned short uRemotePort,const char *pRecvData,int iRecvlen)
{
	TCHAR recvBuf[256]={0};

	if(iRecvlen < 128){
		char  tmpbuf[129];

		memcpy(tmpbuf,pRecvData,iRecvlen);
		tmpbuf[iRecvlen] = 0x00;

		wnsprintf(recvBuf,256,_T("%S:%d(%d) %S \r\n"),pRemoteIP,uRemotePort,iRecvlen,tmpbuf);
	}else
		wnsprintf(recvBuf,256,_T("%S:%d(%d) ...\r\n"),pRemoteIP,uRemotePort,iRecvlen);

	_maindlg->DisRecvData(recvBuf);

	return 0;

}
int CMyNetProc::ProcSendedData(int iRetCode,int iSendlen)
{
	TCHAR recvBuf[256]={0};

	wnsprintf(recvBuf,256,_T("发送信息： RedCode(%d) 长度(%d) \r\n"),iRetCode,iSendlen);
	_maindlg->DisRecvData(recvBuf);
	return 0;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////
LRESULT CMainDlg::OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
{
	// center the dialog on the screen
	CenterWindow();

	// set icons
	HICON hIcon = AtlLoadIconImage(IDR_MAINFRAME, LR_DEFAULTCOLOR, ::GetSystemMetrics(SM_CXICON), ::GetSystemMetrics(SM_CYICON));
	SetIcon(hIcon, TRUE);
	HICON hIconSmall = AtlLoadIconImage(IDR_MAINFRAME, LR_DEFAULTCOLOR, ::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON));
	SetIcon(hIconSmall, FALSE);

	_mcastImp = new ATLANTIS::CMCastNetImp;

	_MyProc = new CMyNetProc(this);
	_mcastImp->AddNetProcImp(_MyProc);

	_BindIPCtrl = (CIPAddressCtrl)GetDlgItem(IDC_IPADDR_BIND);
	_RemoterIPCtrl = (CIPAddressCtrl)GetDlgItem(IDC_IPADDR_REMOTER);

	_SendEdit  = (CEdit)GetDlgItem(IDC_EDIT_SEND);
	_recvEdit  = (CEdit)GetDlgItem(IDC_EDIT_RECV);

	_SflgBtn = (CButton)GetDlgItem(IDC_BTN_SFLAG);

	_bSflg = false;

	return TRUE;
}

LRESULT CMainDlg::OnAppAbout(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	CSimpleDialog<IDD_ABOUTBOX, FALSE> dlg;
	dlg.DoModal();
	return 0;
}

LRESULT CMainDlg::OnOK(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	_mcastImp->RemoveAllProcImp();
	delete _MyProc;
	delete _mcastImp;

	// TODO: Add validation code 
	EndDialog(wID);
	return 0;
}

LRESULT CMainDlg::OnCancel(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	EndDialog(wID);
	return 0;
}


LRESULT CMainDlg::OnBnClickedBtnBind(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: Add your control notification handler code here
	DWORD   dwIP;
	TCHAR   tmpbuf[32];

	_BindIPCtrl.GetAddress(&dwIP);

	CEdit  tmpEdit = (CEdit)GetDlgItem(IDC_EDIT_BINDPORT);

	tmpEdit.GetWindowText(tmpbuf,32);

	UINT16  uport = _ttoi(tmpbuf);

	_mcastImp->SetBindIP (dwIP);
	_mcastImp->SetBindPort(uport);

	return 0;
}

LRESULT CMainDlg::OnBnClickedBtnRemoter(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: Add your control notification handler code here
	DWORD   dwIP;
	TCHAR   tmpbuf[32];

	_RemoterIPCtrl.GetAddress(&dwIP);

	CEdit  tmpEdit = (CEdit)GetDlgItem(IDC_EDIT_RMTPORT);

	tmpEdit.GetWindowText(tmpbuf,32);
	UINT16  uport = _ttoi(tmpbuf);

	_mcastImp->SetRemoteIPAndPort(dwIP,uport);

	return 0;
}


LRESULT CMainDlg::OnBnClickedBtnMcast(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: Add your control notification handler code here
	DWORD   dwIP;
	TCHAR   tmpbuf[32];

	_RemoterIPCtrl.GetAddress(&dwIP);

	CEdit  tmpEdit = (CEdit)GetDlgItem(IDC_EDIT_RMTPORT);

	tmpEdit.GetWindowText(tmpbuf,32);
	UINT16  uport = _ttoi(tmpbuf);

	int iret ;
	if((iret =_mcastImp->JoinMCastGroup(dwIP,uport)) != 0){
		TCHAR  tmpError[128];

		wsprintf(tmpError,_T("JoinMCastGroup，错误码：%d"),iret);
		MessageBox(tmpError);
	}

	return 0;
}


LRESULT CMainDlg::OnBnClickedBtnStart(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: Add your control notification handler code here
	int iret ;
	if((iret =_mcastImp->StartRecvData()) != 0){
		TCHAR  tmpError[128];

		wsprintf(tmpError,_T("启动接收失败，错误码：%d"),iret);
		MessageBox(tmpError);
	}

	return 0;
}


LRESULT CMainDlg::OnBnClickedBtnStop(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: Add your control notification handler code here
	_mcastImp->StopRecvData();

	return 0;
}


LRESULT CMainDlg::OnBnClickedBtnClear(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: Add your control notification handler code here

	_recvEdit.SetWindowText(_T(""));
	return 0;
}


LRESULT CMainDlg::OnBnClickedBtnSudp(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: Add your control notification handler code here
	CHAR  tmpbuf[1024];
	int inlen = ::GetDlgItemTextA(m_hWnd,IDC_EDIT_SEND,tmpbuf,1024);

	int iret ;
	if((iret =_mcastImp->SendMsgData(tmpbuf,inlen)) != 0){
		TCHAR  tmpError[128];

		wsprintf(tmpError,_T("SendMsgData，错误码：%d"),iret);
		MessageBox(tmpError);
	}

	return 0;
}


LRESULT CMainDlg::OnBnClickedBtnSmcast(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: Add your control notification handler code here
	CHAR  tmpbuf[1024];
	int inlen = ::GetDlgItemTextA(m_hWnd,IDC_EDIT_SEND,tmpbuf,1024);

	int iret ;
	if((iret =_mcastImp->SendMcastData(tmpbuf,inlen)) != 0){
		TCHAR  tmpError[128];

		wsprintf(tmpError,_T("SendMcastData，错误码：%d"),iret);
		MessageBox(tmpError);
	}

	return 0;
}

void  CMainDlg::DisRecvData(TCHAR *pRecvbuf)
{
	_recvEdit.SetSel(-1,-1);
	_recvEdit.ReplaceSel(pRecvbuf);
	return ;
}


LRESULT CMainDlg::OnBnClickedBtnSflag(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
{
	// TODO: Add your control notification handler code here
	_bSflg = !_bSflg;
	_mcastImp->SetAsyncWriteCallFlag(_bSflg);

	if(_bSflg){
		_SflgBtn.SetWindowText(_T("取消发送回调"));
	}else{
		_SflgBtn.SetWindowText(_T("启用发送回调"));
	}

	return 0;
}
