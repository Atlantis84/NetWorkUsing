// JMBasedOnAceAndCurl.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include "ClientHandler.h"
#include <ace/SOCK_Connector.h>
#include <ace/INET_Addr.h>
#include <ace/Log_Msg.h>
#include <ace/Time_Value.h>
#include <ace/OS.h>
#include <string>
#include <ace/Init_ACE.h>
#include <thread>
#include <curl.h>
#include <vector>
#include <sstream>

using namespace std;

void get(const std::string & url);
std::string performRequest(const std::string & url, const std::string & data, bool isPost);
size_t WriteCallback(void * contents, size_t size, size_t nmemb, void * userp);

ClientHandler* client_spray = new ClientHandler;
ClientHandler* client_wave_soldering = new ClientHandler;
ClientHandler* client_back_AOI = new ClientHandler();


void removeRecordSeparator(std::string& str) {
	std::string result;
	for (char c : str) {
		if ((c != '\x1D') && (c != '\x1E')) {
			result += c;
		}
	}

	std::cout << "the str after process:" << result << endl;
	str = result;
}

void rev_info_from_scanner(const char* data)
{
	std::string tmpStr = data;
	removeRecordSeparator(tmpStr);
	std::string str = "http://10.10.50.30:8097/ProductionForCenterControl/GetProduction?sn=";
	str.append(tmpStr);
	get(str);
}

std::vector<std::string> split_by_colon(const std::string& str) {
	std::vector<std::string> tokens;
	std::stringstream ss(str);
	std::string item;

	while (std::getline(ss, item, ':')) {
		tokens.push_back(item);
	}

	return tokens;
}

std::string remove_first_and_last_char(const std::string& str) {
	if (str.size() < 2) {
		return "";  // 字符串长度不足，返回空字符串
	}

	return str.substr(1, str.size() - 2);
}

std::string extract_tps_template_until_comma(const std::string& input) {
	size_t tps_pos = input.find("tpS_TEMPLATE");
	if (tps_pos == std::string::npos) {
		cout << "the info from mes exist error" << endl;
		return "";
	}

	size_t comma_pos = input.find(',', tps_pos);

	if (comma_pos != std::string::npos) {
		std::string str = input.substr(tps_pos, comma_pos - tps_pos);
		std::vector<std::string> parts = split_by_colon(str);

		return remove_first_and_last_char(parts[1]);
	}
	return "";
}

void change_production_of_spray(const std::string strType)
{
	std::string tp = "";
	if (strType.find("029Z") != std::string::npos)
		tp = "029Z-B";
	else if (strType.find("01J2") != std::string::npos)
		tp = "01J2-A";
	else if (strType.find("01DU") != std::string::npos)
		tp = "01DU-A";
	else if (strType.find("009Q") != std::string::npos)
		tp = "009Q-B";
	else if (strType.find("01J3") != std::string::npos)
		tp = "01J3-B";
	else if (strType.find("01XN") != std::string::npos)
		tp = "01XN";
	else if (strType.find("0157") != std::string::npos)
		tp = "0157-C";
	else if (strType.find("00KJ") != std::string::npos)
		tp = "00KJ";
	else if (strType.find("01CH") != std::string::npos)
		tp = "01CH";
	else if (strType.find("023D") != std::string::npos)
		tp = "023D-D";
	else if (strType.find("0243") != std::string::npos)
		tp = "0243-A";
	else if (strType.find("024Y") != std::string::npos)
		tp = "024Y";
	else if (strType.find("022N") != std::string::npos)
		tp = "022N";
	else if (strType.find("021S") != std::string::npos)
		tp = "021S";
	else if (strType.find("0244") != std::string::npos)
		tp = "0244";
	else
		tp = "029Z-B";

	std::string strToServer = "{\"lineName\":\"M902\",\"stationName\":\"Spray\",\"testFileName\":\"";
	strToServer.append(tp);
	strToServer.append("\"}");
	client_spray->send_data_to_server(strToServer.c_str());
}

void change_production_of_wave_soldering(const std::string strType)
{
	std::string tp = "";
	if (strType.find("01J3") != std::string::npos)
		tp = "01J3-B";
	else if (strType.find("0243") != std::string::npos)
		tp = "0243-A";
	else if (strType.find("01DU") != std::string::npos)
		tp = "01DU-A";
	else if (strType.find("01J2") != std::string::npos)
		tp = "01J2-A";
	else if (strType.find("01XN") != std::string::npos)
		tp = "01XN-A";
	else if (strType.find("009Q") != std::string::npos)
		tp = "009Q-B";
	else if (strType.find("028A") != std::string::npos)
		tp = "028A-A";
	else if (strType.find("00EJ") != std::string::npos)
		tp = "00EJ-B";
	else if (strType.find("00KJ") != std::string::npos)
		tp = "00KJ-C";
	else if (strType.find("01CF") != std::string::npos)
		tp = "01CF-A";
	else if (strType.find("01CH") != std::string::npos)
		tp = "01CH-C";
	else if (strType.find("01K4") != std::string::npos)
		tp = "01K4-A";
	else if (strType.find("01YM") != std::string::npos)
		tp = "01YM-C";
	else if (strType.find("012B") != std::string::npos)
		tp = "012B-C";
	else if (strType.find("021S") != std::string::npos)
		tp = "021S-A";
	else if (strType.find("022K") != std::string::npos)
		tp = "022K-C";
	else if (strType.find("024Y") != std::string::npos)
		tp = "024Y-C";
	else if (strType.find("029Z") != std::string::npos)
		tp = "029Z-B";
	else if (strType.find("0269") != std::string::npos)
		tp = "0269-A";
	else
		tp = "021S-A";

	std::string strToWaveSolderingServer = "{\"lineName\":\"M902\",\"stationName\":\"WaveSoldering\",\"testFileName\":\"";
	strToWaveSolderingServer.append(tp);
	strToWaveSolderingServer.append("\"}");
	client_wave_soldering->send_data_to_server(strToWaveSolderingServer.c_str());
}

void change_production_of_back_aoi(const std::string strType)
{
	std::string tp = "";
	if (strType.find("01J3") != std::string::npos)
		tp = "01J3-B";
	else if (strType.find("0243") != std::string::npos)
		tp = "0243-A";
	else if (strType.find("01DU") != std::string::npos)
		tp = "01DU-A";
	else if (strType.find("01J2") != std::string::npos)
		tp = "01J2-A";
	else if (strType.find("01XN") != std::string::npos)
		tp = "01XN-B";
	else if (strType.find("009Q") != std::string::npos)
		tp = "009Q-B";
	else if (strType.find("0220") != std::string::npos)
		tp = "0220-A";
	else if (strType.find("029Z") != std::string::npos)
		tp = "029Z-B";
	else if (strType.find("01YM") != std::string::npos)
		tp = "01YM-C";
	else if (strType.find("01CH") != std::string::npos)
		tp = "01CH-C";
	else if (strType.find("024Y") != std::string::npos)
		tp = "024Y-C";
	else
		tp = "021S-A";

	std::string strToBackAOIServer = "{\"lineName\":\"M902\",\"stationName\":\"BackAOI\",\"testFileName\":\"";
	strToBackAOIServer.append(tp);
	strToBackAOIServer.append("\"}");
	client_back_AOI->send_data_to_server(strToBackAOIServer.c_str());
}

void get(const std::string & url)
{
	std::string str = performRequest(url, "", false);
	ACE_DEBUG((LM_INFO, ACE_TEXT("Received from Mes: %s\n"), str.c_str()));

	std::string strType = extract_tps_template_until_comma(str);
	change_production_of_spray(strType);
	change_production_of_wave_soldering(strType);
	change_production_of_back_aoi(strType);
}

std::string post(const std::string & url, const std::string & data)
{
	return std::string();
}

std::string performRequest(const std::string & url, const std::string & data, bool isPost)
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

size_t WriteCallback(void * contents, size_t size, size_t nmemb, void * userp)
{
	(static_cast<std::string*>(userp))->append(static_cast<char*>(contents), size * nmemb);
	return size * nmemb;
}

//client
ClientHandler* client = new ClientHandler;
int client_connect_to_server()
{
	ACE::init();
	if (client->connect("10.56.20.117", 23) == -1) {
	//if (client->connect("10.56.20.201", 23) == -1) {
		ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() failed: %s\n"), "connect to sanner failed"));
		delete client;
		return 1;
	}

	ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() success: %s\n"), "connect to sanner success"));
	client->set_call_back(rev_info_from_scanner);

	ACE_Reactor::instance()->run_reactor_event_loop();
	ACE::fini();
	return 0;
}
//client

//client_spray
int client_connect_to_spray_server()
{
	ACE::init();
	if (client_spray->connect("127.0.0.1", 8080) == -1) {
	//if (client_spray->connect("10.56.20.254", 60000) == -1) {
		ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() failed: %s\n"), "connect to spray failed"));
		delete client_spray;
		return 1;
	}
	ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() success: %s\n"), "connect to spray success"));
	ACE_Reactor::instance()->run_reactor_event_loop();
	ACE::fini();
	return 0;
}
//client_spray

//client_wave_soldering
int client_connect_to_wave_soldering_server()
{
	ACE::init();
	if (client_wave_soldering->connect("10.56.20.101", 8008) == -1) {
		ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() failed: %s\n"), "connect to wave soldering failed"));
		delete client_wave_soldering;
		return 1;
	}
	client_wave_soldering->send_data_to_server("jtauto;27508459");
	ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() success: %s\n"), "connect to wave soldering success"));
	ACE_Reactor::instance()->run_reactor_event_loop();
	ACE::fini();
	return 0;
}
//client_wave_soldering

//client_back_AOI
int client_connect_to_back_aoi()
{
	ACE::init();
	if (client_back_AOI->connect("10.56.20.116", 9103) == -1) {
		ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() failed: %s\n"), "connect to back aoi failed"));
		delete client_back_AOI;
		return 1;
	}
	ACE_DEBUG((LM_INFO, ACE_TEXT("curl_easy_perform() success: %s\n"), "connect to back aoi success"));
	ACE_Reactor::instance()->run_reactor_event_loop();
	ACE::fini();
	return 0;
}
//client_back_AOI

int main(int argc, char* argv[])
{
	std::thread tr1(client_connect_to_server);
	tr1.detach();

	std::thread tr2(client_connect_to_spray_server);
	tr2.detach();

	std::thread tr3(client_connect_to_wave_soldering_server);
	tr3.detach();

	std::thread tr4(client_connect_to_back_aoi);
	tr4.detach();
	while (1)
	{
		cout << "***************************等待输入消息***************************" << endl;
		Sleep(1000);
	}
}
