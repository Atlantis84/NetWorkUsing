#pragma once
#include "NetProcImp.h"
using namespace ATLANTIS;
class CDemoNetProcImp :public CNetProcImp
{
public:
	CDemoNetProcImp();

	int ProcRecvData(const char *pRemoteIP, unsigned short uRemotePort, const char *pRecvData, int iRecvlen);

	virtual int ProcSendedData(int iRetCode, int iSendlen);
};

