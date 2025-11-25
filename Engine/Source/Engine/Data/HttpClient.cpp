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
		m_SendData = new HttpData();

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
		if (!m_Data->Running)
		{
			m_Data->Running = true;
			m_Data->Output.clear();

			m_EasyHandle = curl_easy_init();

			curl_easy_setopt(m_EasyHandle, CURLOPT_URL, "https://diiaboss.app.n8n.cloud/webhook/energy-data");

			struct curl_slist* headers = NULL;
			headers = curl_slist_append(headers, "Content-Type: application/json");
			curl_easy_setopt(m_EasyHandle, CURLOPT_HTTPHEADER, headers);

			std::string dashboardRequest = R"({"type":"dashboard_request"})";
			curl_easy_setopt(m_EasyHandle, CURLOPT_COPYPOSTFIELDS, dashboardRequest.c_str());

			curl_easy_setopt(m_EasyHandle, CURLOPT_WRITEFUNCTION, WriteCallback);
			curl_easy_setopt(m_EasyHandle, CURLOPT_WRITEDATA, m_Data);

			CURLMcode addResult = curl_multi_add_handle(m_MultiHandle, m_EasyHandle);
			if (addResult != CURLM_OK)
			{
				std::string errorMessage = curl_multi_strerror(addResult);
				Debug::Log(LogType::Error, "[HttpClient] Failed to add easy handle: " + errorMessage);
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
							//Debug::Log(LogType::Info, "HttpClient Response: " + m_Data->Output);
						}
					}
				}).detach();
		}
	}

	void HttpClient::SendToN8N(std::string jsonData)
	{
		CURL* handle = curl_easy_init();

		curl_easy_setopt(handle, CURLOPT_URL, "https://diiaboss.app.n8n.cloud/webhook/send_dashboard");

		struct curl_slist* headers = NULL;
		headers = curl_slist_append(headers, "Content-Type: application/json");
		curl_easy_setopt(handle, CURLOPT_HTTPHEADER, headers);

		curl_easy_setopt(handle, CURLOPT_COPYPOSTFIELDS, jsonData.c_str());

		curl_easy_perform(handle);
		curl_slist_free_all(headers);

		curl_easy_cleanup(handle);
	}

	size_t WriteCallback(char* ptr, size_t size, size_t nmemb, void* userdata)
	{
		size_t totalSize = size * nmemb;
		HttpData* data = static_cast<HttpData*>(userdata);

		data->Output.append(ptr, totalSize);
		data->Modified = true;
		data->Running = false;
		return totalSize;
	}
}
