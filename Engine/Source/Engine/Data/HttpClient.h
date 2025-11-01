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
	};

	class HttpClient
	{
	public:
		HttpClient();
		~HttpClient();

		void GetDashboard();

		HttpData* GetData() { return m_Data; }

	private:
		CURLM* m_MultiHandle;
		CURL* m_EasyHandle;

		HttpData* m_Data;
	};
}

