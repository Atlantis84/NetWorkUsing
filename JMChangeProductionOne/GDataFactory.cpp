#include "GDataFactory.h"
#include <direct.h>
#include <thread>
#include <curl.h>
#include <sstream>
#include <regex>
GDataFactory* GDataFactory::m_pInstance = nullptr;
modbus_t* GDataFactory::m_pModbusObj = nullptr;

void removeTrailingEOT(std::string& str);
void removeRecordSeparator(std::string& str);
size_t WriteCallback(void * contents, size_t size, size_t nmemb, void * userp)
{
	(static_cast<std::string*>(userp))->append(static_cast<char*>(contents), size * nmemb);
	return size * nmemb;
}

MachineConfig GDataFactory::load_config(const std::string & filename)
{
	std::ifstream ifs(filename);
	if (!ifs.is_open()) {
		std::cout << "can not open the config file: " << filename << endl;
	}

	json j;
	ifs >> j;
	return j.get<MachineConfig>();
}

void GDataFactory::init_network_environment()
{
	//Up_Board
	if (m_pConfigInfo.Use_Sign.Up_Board == "1")
	{
		if (connect_to_plc(m_pConfigInfo.Up_Board_Info.Ip_Address.c_str(), std::stoi(m_pConfigInfo.Up_Board_Info.Port_Number)))
		{
			std::cout << "connect to up board success!" << endl;
			//GDataFactory::get_instance()->write_data_to_plc(0, 9999);
		}
		else
			std::cout << "connect to up board failed!" << endl;
	}
	//Up_Board

	//Scanner
	if (m_pConfigInfo.Use_Sign.Scanner == "1")
	{
		std::thread tr1(&GDataFactory::connect_to_scanner, this, m_pConfigInfo.Scanner_Info.Ip_Address.c_str(),
			std::stoi(m_pConfigInfo.Scanner_Info.Port_Number));
		tr1.detach();
	}
	//Scanner

	//Divide_Board
	if (m_pConfigInfo.Use_Sign.Divide_Board == "1")
	{
		std::thread tr2(&GDataFactory::connect_to_divide_board,GDataFactory::get_instance(),m_pConfigInfo.Divide_Board_Info.Ip_Address.c_str(),
			std::stoi(m_pConfigInfo.Divide_Board_Info.Port_Number));
		tr2.detach();
	}
	//Divide_Board

	//Insert_Machine
	if (m_pConfigInfo.Use_Sign.Insert_Machine == "1")
	{
		if (m_pConfigInfo.Insert_Machine_Info.size() != 3)
			std::cout << "insert machine config info exist error,please check the config file" << endl;
		{
			//insert_machine1
			std::thread tr3(&GDataFactory::connect_to_insert_machine1,this,m_pConfigInfo.Insert_Machine_Info[0].Ip_Address.c_str(),
				std::stoi(m_pConfigInfo.Insert_Machine_Info[0].Port_Number));
			tr3.detach();
			//insert_machine1

			//insert_machine2
			std::thread tr4(&GDataFactory::connect_to_insert_machine2, this, m_pConfigInfo.Insert_Machine_Info[1].Ip_Address.c_str(),
				std::stoi(m_pConfigInfo.Insert_Machine_Info[1].Port_Number));
			tr4.detach();
			//insert_machine2

			//insert_machine3
			std::thread tr5(&GDataFactory::connect_to_insert_machine3, this, m_pConfigInfo.Insert_Machine_Info[2].Ip_Address.c_str(),
				std::stoi(m_pConfigInfo.Insert_Machine_Info[2].Port_Number));
			tr5.detach();
			//insert_machine3
		}
	}
	//Insert_Machine

	//Front_CCD
	if (m_pConfigInfo.Use_Sign.Front_CCD == "1")
	{
		std::thread tr6(&GDataFactory::connect_to_front_ccd,this,m_pConfigInfo.Front_CCD_Info.Ip_Address.c_str(),
			std::stoi(m_pConfigInfo.Front_CCD_Info.Port_Number));
		tr6.detach();
	}
	//Front_CCD

	//Wave_Soldering
	if (m_pConfigInfo.Use_Sign.Wave_Soldering == "1")
	{
		std::thread tr7(&GDataFactory::connect_to_wave_soldering,this,m_pConfigInfo.Wave_Soldering_Info.Ip_Address.c_str(),
			std::stoi(m_pConfigInfo.Wave_Soldering_Info.Port_Number));
		tr7.detach();
	}
	//Wave_Soldering

	//Back_AOI
	if (m_pConfigInfo.Use_Sign.Back_AOI == "1")
	{
		std::thread tr8(&GDataFactory::connect_to_back_aoi, this, m_pConfigInfo.Back_AOI_Info.Ip_Address.c_str(),
			std::stoi(m_pConfigInfo.Back_AOI_Info.Port_Number));
		tr8.detach();
	}
	//Back_AOI

	//Glue_Machine
	if (m_pConfigInfo.Use_Sign.Glue_Machine == "1")
	{
		std::thread tr9(&GDataFactory::connect_glue_machine, this, m_pConfigInfo.Glue_Machine_Info.Ip_Address.c_str(),
			std::stoi(m_pConfigInfo.Glue_Machine_Info.Port_Number));
		tr9.detach();
	}
	//Glue_Machine
}

bool GDataFactory::connect_to_plc(const char * ip, int port)
{
	m_pModbusObj = modbus_new_tcp(ip, port);

	if (m_pModbusObj == nullptr) {
		std::cerr << "Failed to create TCP context: " << modbus_strerror(errno) << std::endl;
		return false;
	}

	modbus_set_slave(m_pModbusObj, 1);
	modbus_set_response_timeout(m_pModbusObj, 1, 0);

	if (modbus_connect(m_pModbusObj) == -1) {
		std::cerr << "Connection failed: " << modbus_strerror(errno) << std::endl;
		modbus_free(m_pModbusObj);
		m_pModbusObj = nullptr;
		return false;
	}

	return true;
}

bool GDataFactory::write_data_to_plc(const int addr, uint16_t data)
{
	if (m_pModbusObj == nullptr)
		return false;
	int rs = modbus_write_register(m_pModbusObj, addr, data);
	if (rs == -1)
	{
		std::cout << "modbus write failed!" << endl;
		return false;
	}
	else
	{
		std::cout << "modbus write success!" << endl;
	}
	return true;
}

int GDataFactory::connect_to_scanner(const char * ip, u_short port)
{
	ACE::init();
	if (m_pScannerClientHandler->connect(ip, port) == -1) {
		ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() failed: %s\n"), "connect to sanner failed"));
		delete m_pScannerClientHandler;
		return -1;
	}

	ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() success: %s\n"), "connect to sanner success"));

	ACE_Reactor::instance()->run_reactor_event_loop();
	ACE::fini();
	return 0;
}

void removeTrailingEOT(std::string& str) {
	size_t last_valid = str.find_last_not_of("\x04");
	if (last_valid != std::string::npos) {
		str.resize(last_valid + 1);
	}
	else {
		str.clear();
	}
}

void removeRecordSeparator(std::string& str) {
	std::string result;
	for (char c : str) {
		if ((c != '\x1D')&&(c != '\x1E')) {
			result += c;
		}
	}

	std::cout << "the str after process:" << result << endl;
	str = result;
}

void GDataFactory::rev_from_scanner(const char * data)
{
	std::cout << "rev from scanner:" << data << endl;

	std::string tmpStr = data;
	tmpStr = std::regex_replace(tmpStr,std::regex("\r"),"");
	removeRecordSeparator(tmpStr);
	removeTrailingEOT(tmpStr);

	std::string str = "http://10.10.50.30:8097/ProductionForCenterControl/GetProduction?sn=";
	str.append(tmpStr);
	get(str);
}

void analysis_json(std::string js, std::string& type, std::string& width,std::string& modelcode)
{
	json j = json::parse(js);

	auto& dataInfo = j["dataInfo"];

	for (auto& item : dataInfo) {
		std::string tps_template = item["tpS_TEMPLATE"];
		std::string tht_model_code = item["modeL_CODE"];
		std::string board_size = item["boarD_SIZE"];
		std::regex pattern("W=([0-9.]+)");
		std::smatch match;
		std::string w_value;

		if (std::regex_search(board_size, match, pattern)) {
			w_value = match[1].str();
		}
		else {
			w_value = "N/A";
		}

		type = tps_template;
		width = w_value;
		modelcode = tht_model_code;
	}

}

void GDataFactory::get(const std::string & url)
{
	std::string str = performRequest(url, "", false);
	ACE_DEBUG((LM_INFO, ACE_TEXT("Received from Mes: %s\n"), str.c_str()));

	std::string strType = "";
	std::string strWidth = "";
	std::string strModelCode = "";
	analysis_json(str, strType, strWidth, strModelCode);
	std::cout << "the type is:" << strType.c_str() << endl;
	std::cout << "the width is:" << strWidth.c_str() << endl;
	std::cout << "the model code is:" << strModelCode.c_str() << endl;

	double iwd = std::stod(strWidth);
	iwd = iwd * 10.0;
	uint16_t iwi = iwd;

	if (m_pConfigInfo.Use_Sign.Up_Board == "1")//notify upboard to change production
	{
		write_data_to_plc(32414, iwi);
		Sleep(1000);
		write_data_to_plc(32410, 1);
	}

	if (m_pConfigInfo.Use_Sign.Divide_Board == "1")//notify divide board to change production
		notify_divide_board_to_change_production(strType);
}

void GDataFactory::notify_divide_board_to_change_production(const std::string type)
{
	json j;
	j["linename"] = m_pConfigInfo.Use_Sign.Line_Number;
	j["stationname"] = "Divide_Board";
	j["testFileName"] = "3663.708";

	std::string strJson = j.dump();
	std::cout << strJson << endl;
	m_pDivideBoardClientHandler->send_data_to_server(strJson.c_str());
}

std::string GDataFactory::performRequest(const std::string & url, const std::string & data, bool isPost)
{
	std::string result;
	CURL* curl;
	CURLcode res;
	std::string readBuffer;

	curl = curl_easy_init();
	if (curl) {
		curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
		if (isPost) {
			curl_easy_setopt(curl, CURLOPT_POST, 1L);
			curl_easy_setopt(curl, CURLOPT_POSTFIELDS, data.c_str());

			struct curl_slist* headers = nullptr;
			headers = curl_slist_append(headers, "Content-Type: application/json");
			curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
		}
		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);

		curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
		curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);

		res = curl_easy_perform(curl);
		if (res != CURLE_OK) {
			ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() failed: %s\n"), curl_easy_strerror(res)));
			result = curl_easy_strerror(res);
		}
		else
			result = readBuffer;
		curl_easy_cleanup(curl);
	}
	return result;
}

int GDataFactory::connect_to_divide_board(const char * ip, u_short port)
{
	ACE::init();
	if (m_pDivideBoardClientHandler->connect(ip, port) == -1) {
		ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() failed: %s\n"), "connect to divide board failed"));
		delete m_pDivideBoardClientHandler;
		return -1;
	}

	ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() success: %s\n"), "connect to divide board success"));

	ACE_Reactor::instance()->run_reactor_event_loop();
	ACE::fini();
	return 0;
}

int GDataFactory::connect_to_insert_machine1(const char * ip, u_short port)
{
	ACE::init();
	if (m_pInsertMachine1ClientHandler->connect(ip, port) == -1) {
		ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() failed: %s\n"), "connect to insert machine1 failed"));
		delete m_pInsertMachine1ClientHandler;
		return -1;
	}

	ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() success: %s\n"), "connect to insert machine1 success"));

	ACE_Reactor::instance()->run_reactor_event_loop();
	ACE::fini();
	return 0;
}

int GDataFactory::connect_to_insert_machine2(const char * ip, u_short port)
{
	ACE::init();
	if (m_pInsertMachine2ClientHandler->connect(ip, port) == -1) {
		ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() failed: %s\n"), "connect to insert machine2 failed"));
		delete m_pInsertMachine2ClientHandler;
		return -1;
	}

	ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() success: %s\n"), "connect to insert machine2 success"));

	ACE_Reactor::instance()->run_reactor_event_loop();
	ACE::fini();
	return 0;
}

int GDataFactory::connect_to_insert_machine3(const char * ip, u_short port)
{
	ACE::init();
	if (m_pInsertMachine3ClientHandler->connect(ip, port) == -1) {
		ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() failed: %s\n"), "connect to insert machine3 failed"));
		delete m_pInsertMachine3ClientHandler;
		return -1;
	}

	ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() success: %s\n"), "connect to insert machine3 success"));

	ACE_Reactor::instance()->run_reactor_event_loop();
	ACE::fini();
	return 0;
}

int GDataFactory::connect_to_front_ccd(const char * ip, u_short port)
{
	ACE::init();
	if (m_pFrontCCDClientHandler->connect(ip, port) == -1) {
		ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() failed: %s\n"), "connect to front ccd failed"));
		delete m_pFrontCCDClientHandler;
		return -1;
	}

	ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() success: %s\n"), "connect to front ccd success"));

	ACE_Reactor::instance()->run_reactor_event_loop();
	ACE::fini();
	return 0;
}

int GDataFactory::connect_to_wave_soldering(const char * ip, u_short port)
{
	ACE::init();
	if (m_pWaveSolderingClientHandler->connect(ip, port) == -1) {
		ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() failed: %s\n"), "connect to wave soldering failed"));
		delete m_pWaveSolderingClientHandler;
		return -1;
	}

	ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() success: %s\n"), "connect to wave soldering success"));

	ACE_Reactor::instance()->run_reactor_event_loop();
	ACE::fini();
	return 0;
}

int GDataFactory::connect_to_back_aoi(const char * ip, u_short port)
{
	ACE::init();
	if (m_pBackAOIClientHandler->connect(ip, port) == -1) {
		ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() failed: %s\n"), "connect to back aoi failed"));
		delete m_pBackAOIClientHandler;
		return -1;
	}

	ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() success: %s\n"), "connect to back aoi success"));

	ACE_Reactor::instance()->run_reactor_event_loop();
	ACE::fini();
	return 0;
}

int GDataFactory::connect_glue_machine(const char * ip, u_short port)
{
	ACE::init();
	if (m_pGlueMachineClientHandler->connect(ip, port) == -1) {
		ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() failed: %s\n"), "connect to glue machine failed"));
		delete m_pGlueMachineClientHandler;
		return -1;
	}

	ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() success: %s\n"), "connect to glue machine success"));

	ACE_Reactor::instance()->run_reactor_event_loop();
	ACE::fini();
	return 0;
}

GDataFactory::GDataFactory()
{
	//m_pConfigInfo = load_config(".\\Config.json");
	m_pConfigInfo = load_config("..\\x64\\bin\\Config.json");

	m_pScannerClientHandler = new ClientHandler(Device_Type::Scanner);
	m_pDivideBoardClientHandler = new ClientHandler(Device_Type::DivideBoard);
	m_pInsertMachine1ClientHandler = new ClientHandler(Device_Type::InsertMachine);
	m_pInsertMachine2ClientHandler = new ClientHandler(Device_Type::InsertMachine);
	m_pInsertMachine3ClientHandler = new ClientHandler(Device_Type::InsertMachine);
	m_pFrontCCDClientHandler = new ClientHandler(Device_Type::FrontCCD);
	m_pWaveSolderingClientHandler = new ClientHandler(Device_Type::WaveSoldering);
	m_pBackAOIClientHandler = new ClientHandler(Device_Type::BackAOI);
	m_pGlueMachineClientHandler = new ClientHandler(Device_Type::GlueMachine);

	/*MachineConfig mc = GDataFactory::get_instance()->get_config_info();
	std::cout << GDataFactory::get_instance()->get_config_info().Divide_Board_Info.Port_Number << endl;*/

	
}
