#pragma once
#include <string>
#include <vector>
#include <nlohmann/json.hpp>
#include "DataReader.h"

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

	namespace JSONParser
	{
		static void Parse(BuildingJSONData* data, std::string jsonData)
		{
			if (jsonData == "")
				return;

			DataReader reader("Resources/Data/iot_home_data.csv");

			data->Devices.clear();
			for (int i = 0; i < reader.GetData()->Devices.size(); i++)
			{
				data->Devices.push_back(DeviceJSONData(reader.GetData()->Devices[i].Name));
			}

			nlohmann::json j = nlohmann::json::parse(jsonData);

			// ["current_status"]
			data->TimeStamp = j["timestamp"];
			data->Temperature = j["temperature"];
			data->Humidity = j["humidity"];

			for (int i = 0; i < data->Devices.size(); i++)
			{
				//["appliances"]
				data->Devices[i].IsOn = j["devices"][data->Devices[i].Name].get<int>() != 0;
			}
		}

		static std::string Write(BuildingJSONData* data)
		{
			if (!data)
				return "";

			nlohmann::json j;

			j["timestamp"] = data->TimeStamp;
			j["temperature"] = data->Temperature;
			j["humidity"] = data->Humidity;

			for (int i = 0; i < data->Devices.size(); i++)
			{
				j["devices"][data->Devices[i].Name] = data->Devices[i].IsOn;
			}

			std::string jsonString = j.dump(4);

			return jsonString;
		}
	}
}

