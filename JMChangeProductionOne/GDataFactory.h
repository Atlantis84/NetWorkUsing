#pragma once
#include "ConfigInfo.h"
#include "modbus/modbus.h"
#include "ClientHandler.h"
#include <ace/SOCK_Connector.h>
#include <ace/INET_Addr.h>
#include <ace/Log_Msg.h>
#include <ace/Time_Value.h>
#include <ace/OS.h>
#include <ace/Init_ACE.h>
class GDataFactory
{
public:
	static GDataFactory* get_instance() {
		if (m_pInstance == nullptr)
			m_pInstance = new GDataFactory();
		return m_pInstance;
	}

	ClientHandler* get_divide_board_client_handler()
	{
		return m_pDivideBoardClientHandler;
	}

	MachineConfig get_config_info() { return m_pConfigInfo; }

	//PLC
	bool connect_to_plc(const char* ip,int port);
	bool write_data_to_plc(const int addr, uint16_t data);
	//PLC

	//scanner
	int connect_to_scanner(const char* ip, u_short port);
	void rev_from_scanner(const char* data);
	//scanner

	//Divide_Board
	int connect_to_divide_board(const char* ip, u_short port);
	//Divide_Board

	//Insert_Machine
	int connect_to_insert_machine1(const char* ip, u_short port);
	int connect_to_insert_machine2(const char* ip, u_short port);
	int connect_to_insert_machine3(const char* ip, u_short port);
	//Insert_Machine

	//Front_CCD
	int connect_to_front_ccd(const char* ip, u_short port);
	//Front_CCD

	//Wave_Soldering
	int connect_to_wave_soldering(const char* ip, u_short port);
	//Wave_Soldering

	//Back_AOI
	int connect_to_back_aoi(const char* ip, u_short port);
	//Back_AOI

	//Glue_Machine
	int connect_glue_machine(const char* ip, u_short port);
	//Glue_Machine

	void init_network_environment();

	GDataFactory();

	void get(const std::string & url);
private:
	static GDataFactory* m_pInstance;
	MachineConfig m_pConfigInfo;

	MachineConfig load_config(const std::string& filename);

	static modbus_t* m_pModbusObj;

	ClientHandler* m_pScannerClientHandler;
	ClientHandler* m_pDivideBoardClientHandler;
	ClientHandler* m_pInsertMachine1ClientHandler;
	ClientHandler* m_pInsertMachine2ClientHandler;
	ClientHandler* m_pInsertMachine3ClientHandler;
	ClientHandler* m_pFrontCCDClientHandler;
	ClientHandler* m_pWaveSolderingClientHandler;
	ClientHandler* m_pBackAOIClientHandler;
	ClientHandler* m_pGlueMachineClientHandler;

	std::string performRequest(const std::string & url, const std::string & data, bool isPost);

	void notify_divide_board_to_change_production(const std::string type);
};

