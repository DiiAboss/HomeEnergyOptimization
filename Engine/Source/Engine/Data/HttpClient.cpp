#include "HttpClient.h"
#include <thread>

#include "Engine/Math/Random.h"

#include <nlohmann/json.hpp>

namespace HomeEnergy
{
	static size_t WriteCallback(char* ptr, size_t size, size_t nmemb, void* userdata);

	HttpClient::HttpClient()
	{
		m_Data = new HttpData();

		curl_global_init(CURL_GLOBAL_DEFAULT);
		m_MultiHandle = curl_multi_init();

		//curl_easy_setopt(m_EasyHandle, CURLOPT_URL, "https://diiaboss.app.n8n.cloud/webhook/energy-data");
		//curl_easy_setopt(m_EasyHandle, CURLOPT_WRITEFUNCTION, WriteCallback);
		//curl_easy_setopt(m_EasyHandle, CURLOPT_WRITEDATA, m_Data->Output);
		//curl_multi_add_handle(m_EasyHandle, m_EasyHandle);
	}

	HttpClient::~HttpClient()
	{
		if (m_EasyHandle)
		{
			curl_multi_remove_handle(m_MultiHandle, m_EasyHandle);
			curl_easy_cleanup(m_EasyHandle);
		}

		if (m_MultiHandle)
			curl_multi_cleanup(m_MultiHandle);

		curl_multi_cleanup(m_MultiHandle);
		delete m_Data;
	}

	void HttpClient::GetDashboard()
	{
		m_EasyHandle = curl_easy_init();

		//curl_easy_setopt(m_EasyHandle, CURLOPT_URL, "https://diiaboss.app.n8n.cloud/webhook/energy-data");
		curl_easy_setopt(m_EasyHandle, CURLOPT_URL, "https://httpbin.org/get");
		curl_easy_setopt(m_EasyHandle, CURLOPT_WRITEFUNCTION, WriteCallback);
		curl_easy_setopt(m_EasyHandle, CURLOPT_WRITEDATA, m_Data);

		std::string dashboardRequest = R"({"type":"dashboard_request"})";
		curl_easy_setopt(m_EasyHandle, CURLOPT_POSTFIELDS, dashboardRequest.c_str());

		CURLMcode addResult = curl_multi_add_handle(m_MultiHandle, m_EasyHandle);
		if (addResult != CURLM_OK)
		{
			std::cerr << "[HttpClient] Failed to add easy handle: "
				<< curl_multi_strerror(addResult) << "\n";
			return;
		}

		std::thread([this]()
		{
			int stillRunning = 0;
			curl_multi_perform(m_MultiHandle, &stillRunning);

			while (stillRunning)
			{
				int numfds;
				curl_multi_wait(m_MultiHandle, nullptr, 0, 1000, &numfds);
				curl_multi_perform(m_MultiHandle, &stillRunning);
			}

			CURLMsg* msg;
			int msgs_left;
			while ((msg = curl_multi_info_read(m_MultiHandle, &msgs_left)))
			{
				if (msg->msg == CURLMSG_DONE)
				{
					std::cout << "Response: " << m_Data->Output << std::endl;
				}
			}
		}).detach();
	}

	size_t WriteCallback(char* ptr, size_t size, size_t nmemb, void* userdata)
	{
		size_t totalSize = size * nmemb;
		HttpData* data = static_cast<HttpData*>(userdata);

		nlohmann::json jsonData = {
			{"timestamp", "2025-10-11 20:00:00"},
			{"temperature", Random::GetRandomFloat(-30.0f, 30.0f)},
			{"humidity", Random::GetRandomFloat(-30.0f, 30.0f)},
			{"devices", {
				{"refrigerator", Random::GetRandomInt(0, 1)},
				{"living_room_light", Random::GetRandomInt(0, 1)},
				{"bedroom_light", Random::GetRandomInt(0, 1)},
				{"kitchen_light", Random::GetRandomInt(0, 1)},
				{"hvac_system", Random::GetRandomInt(0, 1)},
				{"washing_machine", Random::GetRandomInt(0, 1)},
				{"dishwasher", Random::GetRandomInt(0, 1)},
				{"television", Random::GetRandomInt(0, 1)},
				{"coffee_maker", Random::GetRandomInt(0, 1)},
				{"microwave", Random::GetRandomInt(0, 1)},
				{"water_heater", Random::GetRandomInt(0, 1)}
			}}
		};

		data->Output = jsonData.dump(4);
		data->Modified = true;
		return totalSize;
	}
}
