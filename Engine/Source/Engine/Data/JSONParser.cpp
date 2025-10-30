#include "JSONParser.h"
#include <nlohmann/json.hpp>
#include "DataReader.h"

namespace HomeEnergy
{
	BuildingJSONData* JSONParser::Parse(std::string jsonData)
	{
		DataReader reader("Resources/Data/iot_home_data.csv");

		BuildingJSONData* parsedData = new BuildingJSONData();

		for (int i = 0; i < reader.GetData()->Devices.size(); i++)
		{
			parsedData->Devices.push_back(DeviceJSONData(reader.GetData()->Devices[i].Name));
		}

		nlohmann::json j = nlohmann::json::parse(jsonData);

		parsedData->TimeStamp = j["current_status"]["timestamp"];
		parsedData->Temperature = j["current_status"]["temperature"];
		parsedData->Humidity = j["current_status"]["humidity"];

		for (int i = 0; i < parsedData->Devices.size(); i++)
		{
			parsedData->Devices[i].IsOn = j["appliances"][parsedData->Devices[i].Name].get<int>() != 0;
		}

		return parsedData;
	}

	std::string JSONParser::Write(BuildingJSONData* data)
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