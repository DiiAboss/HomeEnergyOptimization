#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <ctime>
#include <cassert>
#include <regex>

namespace HomeEnergy
{
	enum class LogType
	{
		Info,
		Warning,
		Error
	};

	class Debug
	{
	public:
		/// <summary>
		/// Outputs a log to the console and adds it to the .log file
		/// </summary>
		/// <param name="level">What level of log</param>
		/// <param name="message">What the log should say</param>
		static void Log(LogType level, const std::string& message);

		static void Assert(bool condition, const std::string& message);
	};
}