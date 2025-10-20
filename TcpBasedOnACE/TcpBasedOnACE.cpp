// TcpBasedOnACE.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include <ace/SOCK_Connector.h>
#include <ace/INET_Addr.h>
#include <ace/Log_Msg.h>
#include <ace/Time_Value.h>
#include <ace/OS.h>
#include <string>
#include <ace/Init_ACE.h>
#include <thread>
#include "ServiceHandler.h"
#include "ClientHandler.h"
#include <curl.h>
#include <vector>
#include <sstream>
using namespace std;

ACE_INET_Addr server_addr(8080, "127.0.0.1");
ACE_SOCK_Stream stream;
ACE_SOCK_Connector connector;
void get(const std::string & url);
std::string performRequest(const std::string & url, const std::string & data, bool isPost);
size_t WriteCallback(void * contents, size_t size, size_t nmemb, void * userp);

ClientHandler* client_spray = new ClientHandler;
ClientHandler* client_wave_soldering = new ClientHandler;

void rev_info_from_scanner(const char* data)
{
	std::string str = "http://10.10.50.30:8097/ProductionForCenterControl/GetProduction?sn=";
	str.append(data);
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

void get(const std::string & url)
{
	std::string str = performRequest(url, "", false);
	ACE_DEBUG((LM_INFO, ACE_TEXT("Received from Mes: %s\n"), str.c_str()));

	std::string strType = extract_tps_template_until_comma(str);
	change_production_of_spray(strType);
	change_production_of_wave_soldering(strType);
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


void connect_to_server() {
	ACE::init();
	ACE_Time_Value timeout(5);
	if (connector.connect(stream, server_addr, &timeout) == -1) {
		ACE_ERROR((LM_ERROR, "Connect failed: %s\n", ACE_OS::strerror(errno)));
		ACE::fini();
		return;
	}
	else
		ACE_DEBUG((LM_DEBUG,"connect to server success\n"));
}

void start_rev()
{
	while (1)
	{
		char buffer[1024];
		ssize_t bytes_received = stream.recv(buffer, sizeof(buffer) - 1);
		if (bytes_received == -1) {
			ACE_ERROR((LM_ERROR, "Recv error: %s\n", ACE_OS::strerror(errno)));
		}
		else if (bytes_received == 0) {
			ACE_DEBUG((LM_DEBUG, "Connection closed by server\n"));
		}
		else {
			buffer[bytes_received] = '\0';
			ACE_DEBUG((LM_DEBUG, "Received: %s\n", buffer));
		}

		Sleep(200);
	}
}

void send_data(const char* message)
{
	size_t message_len = strlen(message);
	if (stream.send_n(message, message_len) == -1) {
		ACE_ERROR((LM_ERROR, "Send failed: %s\n", ACE_OS::strerror(errno)));
		stream.close();
		return;
	}
	else
		ACE_DEBUG((LM_DEBUG,"send msg to server success\n"));
}

//server
typedef ACE_Acceptor<ServiceHandler, ACE_SOCK_Acceptor> ServerAcceptor;

int start_server() {
	ACE::init();
	ACE_INET_Addr addr(8080, ACE_LOCALHOST);
	ServerAcceptor acceptor;

	if (acceptor.open(addr) == -1) {
		ACE_ERROR((LM_ERROR, ACE_TEXT("Port 8080 bind failed\n")));
		return 1;
	}

	ACE_DEBUG((LM_INFO, ACE_TEXT("Server running on port 8080\n")));
	ACE_Reactor::instance()->run_reactor_event_loop();

	ACE::fini();
	return 0;
}
//server

//client
ClientHandler* client = new ClientHandler;
int client_connect_to_server()
{
	ACE::init();
	if (client->connect("10.56.20.117", 23) == -1) {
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

int main(int argc, char* argv[])
{
	/*connect_to_server();

	std::thread tr(start_rev);
	tr.detach();

	char a;
等待输入:std::cin >> a;
	if (a == 'a')
	{
		string requestStr = "{\"lineName\":\"M302\",\"stationName\":\"123\",\"testFileName\":\"13067.412022\"}";
		send_data(requestStr.c_str());
		goto 等待输入;
	}*/

	/*std::thread tr(start_server);
	tr.detach();*/
	std::thread tr1(client_connect_to_server);
	tr1.detach();

	std::thread tr2(client_connect_to_spray_server);
	tr2.detach();

	std::thread tr3(client_connect_to_wave_soldering_server);
	tr3.detach();
	while (1)
	{
		Sleep(1);
	}
	char a;
等待输入:std::cin >> a;
	if (a == 'a')
	{
		client->send_data_to_server("test dataaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
		goto 等待输入;
	}

	return 1;
}
