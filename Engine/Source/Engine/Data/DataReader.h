#pragma once
#include "HomeEnergy.h"

namespace HomeEnergy
{

	struct DeviceData
	{
		DeviceData(std::string name) { Name = name; }
		std::string Name = "";
		bool IsOn = false;
	};

	struct BuildingData
	{
		std::string TimeStamp = "";
		std::string Day = "";
		float Temperature = 0.0f;
		float Humidity = 0.0f;

		std::vector<DeviceData> Devices;
	};

	class DataReader
	{
	public:
		DataReader(std::filesystem::path path);
		
		BuildingData* GetData() { return ReadData; }

	private:
		BuildingData* ReadData;
	};
}

