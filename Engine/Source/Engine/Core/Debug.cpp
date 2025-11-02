#include "Debug.h"

namespace HomeEnergy
{
	void Debug::Log(LogType level, const std::string& message)
	{
		// If the message is empty, return
		if (message.empty())
			return;

		std::ostringstream logStream;
		std::string outputMessage;
		// Depending on the level, change the text colour and prefix
		switch (level)
		{
			case LogType::Info:
				logStream << "\033[37m[Info] " << message << std::endl; // Outputs a white message
				outputMessage = "[Info] " + message + "\n";
				break;
			case LogType::Warning:
				logStream << "\033[33m[Warning] " << message << std::endl; // Outputs a yellow message
				outputMessage = "[Warning] " + message + "\n";
				break;
			case LogType::Error:
				logStream << "\033[31m[Error] " << message << std::endl; // Outputs a red message
				outputMessage = "[Error] " + message + "\n";
				break;
			default:
				break;
		}

		// Output the message
		std::cout << logStream.str();

		// Return the colour back to default
		std::cout << "\033[0m";

		// Append log file
		std::ofstream logFile;

		logFile.open("HomeEnergy.log", std::ios::app);
		if (logFile.is_open())
		{
			logFile << outputMessage;
		}
		else
		{
			logFile = std::ofstream("HomeEnergy.log");
			logFile << outputMessage;
		}

		logFile.close();
	}

	void Debug::LogInfo(const std::string& message)
	{
		Log(LogType::Info, message);
	}

	void Debug::LogWarning(const std::string& message)
	{
		Log(LogType::Warning, message);
	}

	void Debug::LogError(const std::string& message)
	{
		Log(LogType::Error, message);
	}

	void Debug::Assert(bool condition, const std::string& message)
	{
		if (!(condition))
		{
			Log(LogType::Error, "Assertion failed: " + std::string(message));
			std::abort();
		}
	}
}