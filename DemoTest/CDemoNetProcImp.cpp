#include "CDemoNetProcImp.h"
#include <iostream>
CDemoNetProcImp::CDemoNetProcImp()
{
}

int CDemoNetProcImp::ProcRecvData(const char * pRemoteIP, unsigned short uRemotePort, const char * pRecvData, int iRecvlen)
{
	std::cout << "remote address:" << pRemoteIP
		<< " remote port:" << uRemotePort << " rev info is:" << pRecvData << " rev length is:" << iRecvlen << std::endl;
	return 0;
}

int CDemoNetProcImp::ProcSendedData(int iRetCode, int iSendlen)
{
	return 0;
}
