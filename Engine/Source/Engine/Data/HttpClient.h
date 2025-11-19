#pragma once
#include <curl/curl.h>
#include "HomeEnergy.h"

namespace HomeEnergy
{
	class HttpData
	{
	public:
		HttpData() = default;

		std::string Input;
		std::string Output;
		bool Modified = false;
		bool Running = false;
	};

	class HttpClient
	{
	public:
		HttpClient();
		~HttpClient();

		void GetDashboard();
		static void SendTON8N(std::string jsonData);

		HttpData* GetData() { return m_Data; }

	private:
		CURLM* m_MultiHandle;
		CURL* m_EasyHandle;

		CURLM* m_SendMultiHandle;
		CURL* m_SendEasyHandle;

		HttpData* m_Data;
		HttpData* m_SendData;
	};
}

