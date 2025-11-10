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
		float DeviceUsage = 120.0f;
	};

	struct RecommendationJSONData
	{
		RecommendationJSONData() = default;
		RecommendationJSONData(std::string name) { Name = name; }
		std::string Name = "";
		bool MLWarn = false;
		std::string MLReason = "";
		bool TurnOn = false;
	};

	struct BuildingJSONData
	{
		std::string TimeStamp = "";
		float Temperature = 0.0f;
		float Humidity = 0.0f;

		std::vector<DeviceJSONData> Devices;
		std::vector<RecommendationJSONData> Recommendations;
	};

	namespace JSONParser
	{
		static void Parse(BuildingJSONData* data, std::string jsonData)
		{
			if (jsonData == "")
				return;

			DataReader reader("Resources/Data/iot_home_data.csv");

			data->Devices.clear();
			data->Recommendations.clear();
			for (int i = 0; i < 4; i++)
			{
				data->Devices.push_back(DeviceJSONData(reader.GetData()->Devices[i].Name));
			}

			Debug::LogError(jsonData);

			nlohmann::json j = nlohmann::json::parse(jsonData);

			// ["current_status"]
			//data->TimeStamp = j["analysis"]["conditions"]["timestamp"];
			data->Temperature = j["analysis"]["conditions"]["temperature"];
			data->Humidity = j["analysis"]["conditions"]["humidity"];

			for (int i = 0; i < data->Devices.size(); i++)
			{
				//["appliances"]
				//data->Devices[i].IsOn = j["appliances"][data->Devices[i].Name].get<int>() != 0;
			}

			int recommendations = j["recommendations"].size();

			for (auto recommendation : j["recommendations"])
			{
				for (int i = 0; i < data->Devices.size(); i++)
				{
					if (recommendation["device_id"] == data->Devices[i].Name)
					{
						RecommendationJSONData rec;
						rec.Name = recommendation["device_id"];
						rec.MLReason = recommendation["reason"];
						rec.MLWarn = recommendation["has_recommendation"].get<bool>();

						if (rec.MLWarn)
						{
							std::string state = recommendation["recommended_state"];
							rec.TurnOn = state == "off" ? false : true;
							data->Recommendations.push_back(rec);
						}
					}
				}

			}
		}

		static std::string Write(BuildingJSONData* data)
		{
			if (!data)
				return "";

			nlohmann::json j;

			for (const auto& device : data->Devices)
			{
				j.push_back({
					{"device_id", device.Name},
					{"desired_state", device.IsOn ? "on" : "off"}
					});
			}

			std::string jsonString = j.dump(4);

			Debug::LogWarning(jsonString);

			return jsonString;
		}
	}
}

