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
		bool MLWarn = false;
		bool IsOn = false;
		std::string MLReason = "";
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
			data->TimeStamp = j["current_status"]["timestamp"];
			data->Temperature = j["current_status"]["temperature"];
			data->Humidity = j["current_status"]["humidity"];

			for (int i = 0; i < data->Devices.size(); i++)
			{
				//["appliances"]
				//data->Devices[i].IsOn = j["appliances"][data->Devices[i].Name].get<int>() != 0;
			}

			int recommendations = j["ml_recommendations"]["recommendations"].size();

			for (auto recommendation : j["ml_recommendations"]["recommendations"])
			{
				for (int i = 0; i < data->Devices.size(); i++)
				{
					if (recommendation["device_id"] == data->Devices[i].Name)
					{
						data->Devices[i].MLWarn = recommendation["has_recommendation"].get<bool>();
						data->Devices[i].MLReason = recommendation["reason"];
					}
				}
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
				j["device_id"].push_back(data->Devices[i].Name);
				j["action"].push_back(!(int)data->Devices[i].IsOn);
			}

			std::string jsonString = j.dump(4);

			return jsonString;
		}
	}
}

