#pragma once
#include <nlohmann/json.hpp>
#include <string>
#include <vector>
#include <iostream>
#include <fstream>
using namespace std;
using json = nlohmann::json;

//the info of device
struct DeviceInfo {
	std::string Ip_Address;
	std::string Port_Number;

	// 重载输出运算符，方便调试
	friend std::ostream& operator<<(std::ostream& os, const DeviceInfo& info) {
		return os << "IP: " << info.Ip_Address << ", Port: " << info.Port_Number;
	}
};

struct MachineConfig {
	struct {
		std::string Up_Board;
		std::string Divide_Board;
		std::string Insert_Machine;
		std::string Front_CCD;
		std::string Wave_Soldering;
		std::string Back_AOI;
		std::string Glue_Machine;
		std::string Scanner;
		std::string Line_Number;
	} Use_Sign;

	DeviceInfo Up_Board_Info;
	DeviceInfo Divide_Board_Info;
	std::vector<DeviceInfo> Insert_Machine_Info;
	DeviceInfo Front_CCD_Info;
	DeviceInfo Wave_Soldering_Info;
	DeviceInfo Back_AOI_Info;
	DeviceInfo Glue_Machine_Info;
	DeviceInfo Scanner_Info;
};

// JSON反序列化
inline void from_json(const json& j, DeviceInfo& d) {
	j.at("Ip_Address").get_to(d.Ip_Address);
	j.at("Port_Number").get_to(d.Port_Number);
}

inline void from_json(const json& j, MachineConfig& config) {
	// 解析Use_Sign部分
	const auto& use_sign = j.at("Use_Sign");
	use_sign.at("Up_Board").get_to(config.Use_Sign.Up_Board);
	use_sign.at("Divide_Board").get_to(config.Use_Sign.Divide_Board);
	use_sign.at("Insert_Machine").get_to(config.Use_Sign.Insert_Machine);
	use_sign.at("Front_CCD").get_to(config.Use_Sign.Front_CCD);
	use_sign.at("Wave_Soldering").get_to(config.Use_Sign.Wave_Soldering);
	use_sign.at("Back_AOI").get_to(config.Use_Sign.Back_AOI);
	use_sign.at("Glue_Machine").get_to(config.Use_Sign.Glue_Machine);
	use_sign.at("Scanner").get_to(config.Use_Sign.Scanner);
	use_sign.at("Line_Number").get_to(config.Use_Sign.Line_Number);

	// 解析各设备信息
	j.at("Up_Board_Info").get_to(config.Up_Board_Info);
	j.at("Divide_Board_Info").get_to(config.Divide_Board_Info);
	j.at("Insert_Machine_Info").get_to(config.Insert_Machine_Info);
	j.at("Front_CCD_Info").get_to(config.Front_CCD_Info);
	j.at("Wave_Soldering_Info").get_to(config.Wave_Soldering_Info);
	j.at("Back_AOI_Info").get_to(config.Back_AOI_Info);
	j.at("Glue_Machine_Info").get_to(config.Glue_Machine_Info);
	j.at("Scanner_Info").get_to(config.Scanner_Info);
}

enum class Device_Type {
	Scanner = 100,
	DivideBoard = 101,
	InsertMachine = 102,
	FrontCCD = 103,
	WaveSoldering = 104,
	BackAOI = 105,
	GlueMachine = 106
};