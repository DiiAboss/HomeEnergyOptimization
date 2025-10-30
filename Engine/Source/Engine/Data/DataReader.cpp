#include "DataReader.h"

namespace HomeEnergy
{
	DataReader::DataReader(std::filesystem::path path)
	{
		ReadData = new BuildingData();

		std::fstream file;
		file.open(path, std::ios::in);

		if (file.is_open())
		{
			std::vector<std::string> row;
			std::string line, word, temp;
			bool isFirstLine = true;
			while (file)
			{
				row.clear();

				// read an entire row and
				// store it in a string variable 'line'
				getline(file, line);

				// used for breaking words
				std::stringstream s(line);

				// read every column data of a row and
				// store it in a string variable, 'word'
				while (getline(s, word, ','))
				{
					// add all the column data
					// of a row to a vector
					row.push_back(word);
				}

				if (!line.empty() && isFirstLine)
				{
					// Push results into section
					ReadData->TimeStamp = row[0];
					ReadData->Day = row[1];
					//ReadData->Temperature = stoi(row[2]);
					//ReadData->Humidity = stoi(row[3]);
					ReadData->Devices.push_back(DeviceData(row[4]));
					ReadData->Devices.push_back(DeviceData(row[5]));
					ReadData->Devices.push_back(DeviceData(row[6]));
					ReadData->Devices.push_back(DeviceData(row[7]));
					ReadData->Devices.push_back(DeviceData(row[8]));
					ReadData->Devices.push_back(DeviceData(row[9]));
					ReadData->Devices.push_back(DeviceData(row[10]));
					ReadData->Devices.push_back(DeviceData(row[11]));
					ReadData->Devices.push_back(DeviceData(row[12]));
					ReadData->Devices.push_back(DeviceData(row[13]));
					ReadData->Devices.push_back(DeviceData(row[14]));
					isFirstLine = false;
				}
			}

			file.close();
		}
		else
		{
			Debug::Log(LogType::Error, "CSV File not found");
		}
	}
}