#include "DataReader.h"

namespace HomeEnergy
{
	DataReader::DataReader(std::filesystem::path path)
	{
		std::fstream file;
		file.open(path, std::ios::in);

		if (file.is_open())
		{
			std::vector<std::string> row;
			std::string line, word, temp;
			while (file >> temp)
			{
				BuildingData lineData;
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

				if (!line.empty())
				{
					// Push results into section
					lineData.TimeStamp = row[0];
					lineData.Hour = stoi(row[1]);
					lineData.Day = stoi(row[2]);
					lineData.IsWeekend = stoi(row[3]);
					lineData.Temperature = stod(row[4]);
					lineData.Occupancy = stoi(row[5]);
					lineData.TotalPowerKW = stod(row[6]);
					lineData.EneryCostCAD = stod(row[7]);
					if (row[8] == "True" || row[8] == "TRUE")
						lineData.IsOptimal = true;
					else
						lineData.IsOptimal = false;
					lineData.LightsClassroom = stod(row[9]);
					lineData.LightsHallway = stod(row[10]);
					lineData.HVACSystem = stod(row[11]);
					lineData.ComputersLab = stod(row[12]);
					lineData.Projectors = stod(row[13]);
					lineData.VendingMachines = stod(row[14]);
					lineData.Elevators = stod(row[15]);
					lineData.WaterHeater = stod(row[16]);
					ReadData.push_back(lineData);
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