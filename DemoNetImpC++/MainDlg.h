// MainDlg.h : interface of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////
#pragma once

#include "stdafx.h"

class CMyNetProc;

class CMainDlg : public CDialogImpl<CMainDlg>
{
private:

	CMyNetProc *         _MyProc;
	ATLANTIS::CMCastNetImp  *_mcastImp;

	CIPAddressCtrl      _BindIPCtrl;
	CIPAddressCtrl      _RemoterIPCtrl;

	CEdit               _SendEdit,_recvEdit;
	CButton             _SflgBtn;
	bool                _bSflg;
public:
	enum { IDD = IDD_MAINDLG };

	void  DisRecvData(TCHAR *pRecvbuf);

	BEGIN_MSG_MAP(CMainDlg)
		MESSAGE_HANDLER(WM_INITDIALOG, OnInitDialog)
		COMMAND_ID_HANDLER(ID_APP_ABOUT, OnAppAbout)
		COMMAND_ID_HANDLER(IDOK, OnOK)
		COMMAND_ID_HANDLER(IDCANCEL, OnCancel)
		COMMAND_HANDLER(IDC_BTN_BIND, BN_CLICKED, OnBnClickedBtnBind)
		COMMAND_HANDLER(IDC_BTN_REMOTER, BN_CLICKED, OnBnClickedBtnRemoter)
		COMMAND_HANDLER(IDC_BTN_MCAST, BN_CLICKED, OnBnClickedBtnMcast)
		COMMAND_HANDLER(IDC_BTN_Start, BN_CLICKED, OnBnClickedBtnStart)
		COMMAND_HANDLER(IDC_BTN_Stop, BN_CLICKED, OnBnClickedBtnStop)
		COMMAND_HANDLER(IDC_BTN_CLEAR, BN_CLICKED, OnBnClickedBtnClear)
		COMMAND_HANDLER(IDC_BTN_SUDP, BN_CLICKED, OnBnClickedBtnSudp)
		COMMAND_HANDLER(IDC_BTN_SMCAST, BN_CLICKED, OnBnClickedBtnSmcast)
		COMMAND_HANDLER(IDC_BTN_SFLAG, BN_CLICKED, OnBnClickedBtnSflag)
	END_MSG_MAP()

// Handler prototypes (uncomment arguments if needed):
//	LRESULT MessageHandler(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/)
//	LRESULT CommandHandler(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/)
//	LRESULT NotifyHandler(int /*idCtrl*/, LPNMHDR /*pnmh*/, BOOL& /*bHandled*/)

	LRESULT OnInitDialog(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& /*bHandled*/);
	LRESULT OnAppAbout(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnOK(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnCancel(WORD /*wNotifyCode*/, WORD wID, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBnClickedBtnBind(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBnClickedBtnRemoter(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBnClickedBtnMcast(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBnClickedBtnStart(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBnClickedBtnStop(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBnClickedBtnClear(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBnClickedBtnSudp(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBnClickedBtnSmcast(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
	LRESULT OnBnClickedBtnSflag(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
};

class CMyNetProc: public ATLANTIS::CNetProcImp
{
private:
	CMainDlg * _maindlg;
public:
	CMyNetProc(CMainDlg *pdlg){
		_maindlg = pdlg;
	}
	virtual int ProcRecvData(const char *pRemoteIP,unsigned short uRemotePort,const char *pRecvData,int iRecvlen);
	virtual int ProcSendedData(int iRetCode,int iSendlen);
};