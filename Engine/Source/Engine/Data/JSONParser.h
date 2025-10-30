#pragma once
#include <string>
#include <vector>

namespace HomeEnergy
{
	struct DeviceJSONData
	{
		DeviceJSONData() = default;
		DeviceJSONData(std::string name) { Name = name; }
		std::string Name = "";
		bool IsOn = false;
	};

	struct BuildingJSONData
	{
		std::string TimeStamp = "";
		float Temperature = 0.0f;
		float Humidity = 0.0f;

		std::vector<DeviceJSONData> Devices;
	};

	class JSONParser
	{
	public:
		BuildingJSONData* Parse(std::string jsonData);
		std::string Write(BuildingJSONData* data);

	private:
	};
}

