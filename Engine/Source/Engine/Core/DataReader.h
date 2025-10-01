#pragma once
#include "HomeEnergy.h"

namespace HomeEnergy
{
	struct BuildingData
	{
		std::string TimeStamp;
		int Hour;
		int Day;
		bool IsWeekend;
		double Temperature;
		int Occupancy;
		double TotalPowerKW;
		double EneryCostCAD;
		bool IsOptimal;
		double LightsClassroom;
		double LightsHallway;
		double HVACSystem;
		double ComputersLab;
		double Projectors;
		double VendingMachines;
		double Elevators;
		double WaterHeater;
	};

	class DataReader
	{
	public:
		DataReader(std::filesystem::path path);
		
	private:
		std::vector<BuildingData> ReadData;
	};
}

