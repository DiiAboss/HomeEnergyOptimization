#include "RuntimeLayer.h"
#include "Engine/Audio/SoundSource.h"
#include "Engine/Audio/Sound.h"
#include "Engine/UI/UIElement.h"
#include "Engine/UI/Elements/UIBlock.h"
#include "Engine/UI/Elements/UIButton.h"
#include "Engine/UI/Elements/UIImageButton.h"
#include "Engine/UI/Elements/UIToggle.h"
#include "Engine/UI/Elements/UIImage.h"
#include "Engine/UI/Elements/UILabel.h"
#include "Engine/UI/Elements/UIContainer.h"
#include "Engine/UI/Elements/UIDevicePreview.h"
#include "Engine/UI/Elements/UIDevice.h"
#include "Engine/UI/Elements/UIGridContainer.h"
#include "Engine/UI/Elements/UIRecommendation.h"
#include <imgui.h>

#include "Engine/Renderer/Framebuffer.h"

#include "Engine/Core/SaveSystem.h"
#include "Engine/Core/Window.h"

#include <stdio.h>
#include <curl/curl.h>

#include <torch/torch.h>
#include <torch/script.h>

#include <string>
#include <iostream>
#include <thread>
#include <Engine/UI/Elements/UIDevice.h>

#include "Engine/Math/Random.h"

#include <time.h> // Import the ctime library
#include "Engine/Data/DataReader.h"
#include "Engine/Data/JSONParser.h"
#include "Engine/Data/HttpClient.h"

namespace HomeEnergy
{
	RuntimeLayer::RuntimeLayer(std::string name) : Layer(name)
	{
		m_SelectSource = CreateRef<SoundSource>();
		m_HoverSource = CreateRef<SoundSource>();

		m_SelectSound = CreateRef<Sound>("Resources/Audio/forward.wav");
		m_HoverSound = CreateRef<Sound>("Resources/Audio/cursor.wav");

		m_SelectSource->SetSound(m_SelectSound->GetSound());
		m_SelectSource->SetVolume(0.5f);

		m_HoverSource->SetSound(m_HoverSound->GetSound());
		m_HoverSource->SetVolume(0.5f);

		m_UIManager = CreateRef<UIManager>();

		m_Client = CreateRef<HttpClient>();
	}

	void RuntimeLayer::OnAttach()
	{
		Application::Get().GetWindow()->GetWidth();

		m_ProgramBG = CreateRef<UIImage>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2), Application::Get().GetWindow()->GetHeight() / 2.5), glm::vec2(Application::Get().GetWindow()->GetWidth() * 10.0f, Application::Get().GetWindow()->GetHeight() * 10.0f));
		m_ProgramBG->SetElementIndex(m_ElementCount);
		m_ElementCount++;
		m_ProgramBG->SetZIndex(-0.5f);
		m_ProgramBG->SetImage("Resources/Textures/White.png");
		m_ProgramBG->SetDisableEvents(true);
		m_UIManager->PushUIElement(m_ProgramBG);

		m_RefreshButton = CreateRef<UIImageButton>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 1.2f), Application::Get().GetWindow()->GetHeight() / 1.075f), glm::vec2(500.0f));
		m_RefreshButton->InitializeImageButton(m_UIManager, m_ElementCount);
		m_ElementCount++;
		m_RefreshButton->SetZIndex(0.5f);
		m_RefreshButton->SetButtonImage("Resources/Textures/Refresh.png");
		m_RefreshButton->AssignImageFunction([&]()
			{
				UpdateData();
			});
		m_UIManager->PushUIElement(m_RefreshButton);

		m_SettingsButton = CreateRef<UIImageButton>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 1.15f), Application::Get().GetWindow()->GetHeight() / 1.075f), glm::vec2(500.0f));
		m_SettingsButton->InitializeImageButton(m_UIManager, m_ElementCount);
		m_ElementCount++;
		m_SettingsButton->SetZIndex(0.5f);
		m_SettingsButton->SetButtonImage("Resources/Textures/Settings.png");
		m_SettingsButton->AssignImageFunction([&]()
			{
				// Settings menu open
				{
					Ref<UIRecommendation> rec = CreateRef<UIRecommendation>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2.0f), Application::Get().GetWindow()->GetHeight() / 1.65f), glm::vec2(500.0f));
					RecomendationInformation info;
					info.DeviceTitle = "refrigerator";
					info.MLReason = "ML recommends turning on this device.";
					info.TurnOn = true;
					rec->Initialize(m_UIManager, m_ElementCount, this, info);
					m_ElementCount++;
					rec->SetDisableEvents(true);
					m_ReccomendationGrid->AddElement(rec);
					m_UIManager->PushUIElement(rec);
					m_Recommendations.push_back(rec.get());
				}

				{
					Ref<UIRecommendation> rec = CreateRef<UIRecommendation>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2.0f), Application::Get().GetWindow()->GetHeight() / 1.65f), glm::vec2(500.0f));
					RecomendationInformation info;
					info.DeviceTitle = "living_room_light";
					info.MLReason = "ML recommends turning off this device.";
					info.TurnOn = false;
					rec->Initialize(m_UIManager, m_ElementCount, this, info);
					m_ElementCount++;
					rec->SetDisableEvents(true);
					m_ReccomendationGrid->AddElement(rec);
					m_UIManager->PushUIElement(rec);
					m_Recommendations.push_back(rec.get());
				}

				{
					Ref<UIRecommendation> rec = CreateRef<UIRecommendation>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2.0f), Application::Get().GetWindow()->GetHeight() / 1.65f), glm::vec2(500.0f));
					RecomendationInformation info;
					info.DeviceTitle = "bedroom_light";
					info.MLReason = "ML recommends turning off this device.";
					info.TurnOn = false;
					rec->Initialize(m_UIManager, m_ElementCount, this, info);
					m_ElementCount++;
					rec->SetDisableEvents(true);
					m_ReccomendationGrid->AddElement(rec);
					m_UIManager->PushUIElement(rec);
					m_Recommendations.push_back(rec.get());
				}
			});
		m_UIManager->PushUIElement(m_SettingsButton);

		m_ExitButton = CreateRef<UIImageButton>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 1.1f), Application::Get().GetWindow()->GetHeight() / 1.075f), glm::vec2(500.0f));
		m_ExitButton->InitializeImageButton(m_UIManager, m_ElementCount);
		m_ElementCount++;
		m_ExitButton->SetZIndex(0.5f);
		m_ExitButton->SetButtonImage("Resources/Textures/Exit.png");
		m_ExitButton->AssignImageFunction([&]()
			{
				exit(0);
			});
		m_UIManager->PushUIElement(m_ExitButton);

		m_ProgramTitle = CreateRef<UILabel>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 4.0f), Application::Get().GetWindow()->GetHeight() / 1.07f), glm::vec2(1000.0f));
		m_ProgramTitle->SetText("Smart Home Energy Optimizer");
		m_ProgramTitle->SetElementIndex(m_ElementCount);
		m_ElementCount++;
		m_ProgramTitle->SetDisableEvents(true);
		m_ProgramTitle->SetZIndex(0.5f);
		m_ProgramTitle->SetColor(glm::vec3(0.0f));
		m_UIManager->PushUIElement(m_ProgramTitle);

		m_ConditionBG = CreateRef<UIImage>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2), Application::Get().GetWindow()->GetHeight() / 1.24f), glm::vec2(Application::Get().GetWindow()->GetWidth() * 8.5f, Application::Get().GetWindow()->GetHeight() * 1.4f));
		m_ConditionBG->SetElementIndex(m_ElementCount);
		m_ElementCount++;
		m_ConditionBG->SetZIndex(0.1f);
		m_ConditionBG->SetDisableEvents(true);
		m_ConditionBG->SetColor(glm::vec4(0.8f, 0.8f, 0.8f, 1.0f));
		m_UIManager->PushUIElement(m_ConditionBG);

		m_ConditionTitle = CreateRef<UILabel>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 7.0f), Application::Get().GetWindow()->GetHeight() / 1.18f), glm::vec2(500.0f));
		m_ConditionTitle->SetText("Current Conditions");
		m_ConditionTitle->SetElementIndex(m_ElementCount);
		m_ElementCount++;
		m_ConditionTitle->SetZIndex(0.5f);
		m_ConditionTitle->SetDisableEvents(true);
		m_ConditionTitle->SetColor(glm::vec3(0.0f));
		m_UIManager->PushUIElement(m_ConditionTitle);

		m_ConditionGrid = CreateRef<UIGridContainer>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 5.0f), Application::Get().GetWindow()->GetHeight() / 1.25f), glm::vec2(0.5f));
		m_ConditionGrid->SetColumns(4);
		m_ConditionGrid->SetMaxStep(400);
		m_ConditionGrid->SetElementIndex(m_ElementCount);
		m_ElementCount++;
		m_ConditionGrid->SetDisableEvents(true);
		m_UIManager->PushUIElement(m_ConditionGrid);

		m_TemperatureBlock = CreateRef<UIBlock>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2.0f) - 256, Application::Get().GetWindow()->GetHeight() / 1.25f), glm::vec2(1500.0f, 750.0f));
		m_TemperatureBlock->InitialzeBlock(m_UIManager, m_ElementCount, "Temperature");
		m_TemperatureBlock->SetElementIndex(m_ElementCount);
		m_TemperatureBlock->SetDisableEvents(true);
		m_TemperatureBlock->SetBlockText("0.0C");
		m_ElementCount++;
		m_UIManager->PushUIElement(m_TemperatureBlock);
		m_ConditionGrid->AddElement(m_TemperatureBlock);

		m_HumidityBlock = CreateRef<UIBlock>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2.0f) - 256, Application::Get().GetWindow()->GetHeight() / 1.25f), glm::vec2(1500.0f, 750.0f));
		m_HumidityBlock->InitialzeBlock(m_UIManager, m_ElementCount, "Humidity");
		m_HumidityBlock->SetElementIndex(m_ElementCount);
		m_HumidityBlock->SetDisableEvents(true);
		m_HumidityBlock->SetBlockText("0%");
		m_ElementCount++;
		m_UIManager->PushUIElement(m_HumidityBlock);
		m_ConditionGrid->AddElement(m_HumidityBlock);

		m_PowerBlock = CreateRef<UIBlock>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2.0f) - 256, Application::Get().GetWindow()->GetHeight() / 1.25f), glm::vec2(1500.0f, 750.0f));
		m_PowerBlock->InitialzeBlock(m_UIManager, m_ElementCount, "Total Power");
		m_PowerBlock->SetElementIndex(m_ElementCount);
		m_PowerBlock->SetDisableEvents(true);
		m_PowerBlock->SetBlockText("2,450W");
		m_ElementCount++;
		m_UIManager->PushUIElement(m_PowerBlock);
		m_ConditionGrid->AddElement(m_PowerBlock);

		m_OccupancyBlock = CreateRef<UIBlock>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2.0f) - 256, Application::Get().GetWindow()->GetHeight() / 1.25f), glm::vec2(1500.0f, 750.0f));
		m_OccupancyBlock->InitialzeBlock(m_UIManager, m_ElementCount, "Occupancy");
		m_OccupancyBlock->SetElementIndex(m_ElementCount);
		m_OccupancyBlock->SetDisableEvents(true);
		m_OccupancyBlock->SetBlockText("0");
		m_ElementCount++;
		m_UIManager->PushUIElement(m_OccupancyBlock);
		m_ConditionGrid->AddElement(m_OccupancyBlock);

		// Recomendation
		m_RecommendationBG = CreateRef<UIImage>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2), Application::Get().GetWindow()->GetHeight() / 1.7f), glm::vec2(Application::Get().GetWindow()->GetWidth() * 8.5f, Application::Get().GetWindow()->GetHeight() * 1.8f));
		m_RecommendationBG->SetElementIndex(m_ElementCount);
		m_ElementCount++;
		m_RecommendationBG->SetZIndex(0.1f);
		m_RecommendationBG->SetDisableEvents(true);
		m_RecommendationBG->SetColor(glm::vec4(0.8f, 0.8f, 0.8f, 1.0f));
		m_UIManager->PushUIElement(m_RecommendationBG);

		m_RecommendationTitle = CreateRef<UILabel>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 6.5f), Application::Get().GetWindow()->GetHeight() / 1.55f), glm::vec2(500.0f));
		m_RecommendationTitle->SetText("ML Recommendations");
		m_RecommendationTitle->SetElementIndex(m_ElementCount);
		m_ElementCount++;
		m_RecommendationTitle->SetZIndex(0.5f);
		m_RecommendationTitle->SetColor(glm::vec3(0.0f));
		m_RecommendationTitle->SetDisableEvents(true);
		m_UIManager->PushUIElement(m_RecommendationTitle);

		m_ReccomendationGrid = CreateRef<UIGridContainer>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 4.0f), Application::Get().GetWindow()->GetHeight() / 1.65f), glm::vec2(0.5f));
		m_ReccomendationGrid->SetColumns(8);
		m_ReccomendationGrid->SetMaxStep(200);
		m_ReccomendationGrid->SetElementIndex(m_ElementCount);
		m_ElementCount++;
		m_ReccomendationGrid->SetDisableEvents(true);
		m_UIManager->PushUIElement(m_ReccomendationGrid);

		m_NoReccomendationLabel = CreateRef<UILabel>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2.0f), Application::Get().GetWindow()->GetHeight() / 1.7f), glm::vec2(500.0f));
		m_NoReccomendationLabel->SetText("");
		m_NoReccomendationLabel->SetElementIndex(m_ElementCount);
		m_ElementCount++;
		m_NoReccomendationLabel->SetZIndex(0.5f);
		m_NoReccomendationLabel->SetColor(glm::vec3(0.0f));
		m_NoReccomendationLabel->SetDisableEvents(true);
		m_UIManager->PushUIElement(m_NoReccomendationLabel);

		// Devices
		m_DeviceBG = CreateRef<UIImage>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 3.65f), Application::Get().GetWindow()->GetHeight() / 4.0f), glm::vec2(Application::Get().GetWindow()->GetWidth() * 4.0f, Application::Get().GetWindow()->GetHeight() * 4.5f));
		m_DeviceBG->SetElementIndex(m_ElementCount);
		m_ElementCount++;
		m_DeviceBG->SetZIndex(0.1f);
		m_DeviceBG->SetDisableEvents(true);
		m_DeviceBG->SetColor(glm::vec4(0.8f, 0.8f, 0.8f, 1.0f));
		m_UIManager->PushUIElement(m_DeviceBG);

		m_DeviceTitle = CreateRef<UILabel>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 9.0f), Application::Get().GetWindow()->GetHeight() / 2.25f), glm::vec2(500.0f));
		m_DeviceTitle->SetText("Devices");
		m_DeviceTitle->SetElementIndex(m_ElementCount);
		m_ElementCount++;
		m_DeviceTitle->SetZIndex(0.5f);
		m_DeviceTitle->SetColor(glm::vec3(0.0f));
		m_DeviceTitle->SetDisableEvents(true);
		m_UIManager->PushUIElement(m_DeviceTitle);

		m_DeviceGrid = CreateRef<UIGridContainer>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 4.0f), Application::Get().GetWindow()->GetHeight() / 2.75), glm::vec2(0.5f));
		m_DeviceGrid->SetColumns(1);
		m_DeviceGrid->SetMaxStep(100);
		m_DeviceGrid->SetElementIndex(m_ElementCount);
		m_ElementCount++;
		m_DeviceGrid->SetDisableEvents(true);
		m_UIManager->PushUIElement(m_DeviceGrid);

		// Load Dataset (TEST)
		DataReader reader("Resources/Data/iot_home_data.csv");

		for (size_t i = 0; i < 4; i++)
		{
			DeviceProperties properties;
			properties.Name = reader.GetData()->Devices[i].Name;
			properties.IsOn = reader.GetData()->Devices[i].IsOn;

			{
				Ref<UIDevice> device = CreateRef<UIDevice>(glm::vec2(0.0f), glm::vec2(0.5f));
				device->InitialzeDevice(properties, m_UIManager, m_ElementCount);
				m_UIManager->PushUIElement(device);
				m_DeviceGrid->AddElement(device);
				m_Devices.push_back(device);
			}
		}

		// Power Usage
		m_UsageBG = CreateRef<UIImage>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 1.4f), Application::Get().GetWindow()->GetHeight() / 4.0f), glm::vec2(Application::Get().GetWindow()->GetWidth() * 4.2f, Application::Get().GetWindow()->GetHeight() * 4.5f));
		m_UsageBG->SetElementIndex(m_ElementCount);
		m_ElementCount++;
		m_UsageBG->SetZIndex(0.1f);
		m_UsageBG->SetDisableEvents(true);
		m_UsageBG->SetColor(glm::vec4(0.8f, 0.8f, 0.8f, 1.0f));
		m_UIManager->PushUIElement(m_UsageBG);

		m_UsageTitle = CreateRef<UILabel>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 1.75f), Application::Get().GetWindow()->GetHeight() / 2.25f), glm::vec2(500.0f));
		m_UsageTitle->SetText("Power Usage");
		m_UsageTitle->SetElementIndex(m_ElementCount);
		m_ElementCount++;
		m_UsageTitle->SetZIndex(0.5f);
		m_UsageTitle->SetColor(glm::vec3(0.0f));
		m_UsageTitle->SetDisableEvents(true);
		m_UIManager->PushUIElement(m_UsageTitle);

		m_GraphImage = CreateRef<UIImage>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 1.4f), Application::Get().GetWindow()->GetHeight() / 3.25), glm::vec2(8000.0f, 2000.0f));
		m_GraphImage->SetElementIndex(m_ElementCount);
		m_ElementCount++;
		m_GraphImage->SetZIndex(0.5f);
		m_GraphImage->SetDisableEvents(true);
		m_UIManager->PushUIElement(m_GraphImage);

		m_UsageGrid = CreateRef<UIGridContainer>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 1.8f), Application::Get().GetWindow()->GetHeight() / 6.0f), glm::vec2(0.5f));
		m_UsageGrid->SetColumns(4);
		m_UsageGrid->SetMaxStep(200);
		m_UsageGrid->SetElementIndex(m_ElementCount);
		m_ElementCount++;
		m_UsageGrid->SetDisableEvents(true);
		m_UIManager->PushUIElement(m_UsageGrid);

		m_CurrentBlock = CreateRef<UIBlock>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2.0f) - 256, Application::Get().GetWindow()->GetHeight() / 1.25f), glm::vec2(1500.0f, 750.0f));
		m_CurrentBlock->InitialzeBlock(m_UIManager, m_ElementCount, "Current");
		m_CurrentBlock->SetElementIndex(m_ElementCount);
		m_CurrentBlock->SetDisableEvents(true);
		m_CurrentBlock->SetBlockText("2400W");
		m_ElementCount++;
		m_UIManager->PushUIElement(m_CurrentBlock);
		m_UsageGrid->AddElement(m_CurrentBlock);

		m_AverageBlock = CreateRef<UIBlock>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2.0f) - 256, Application::Get().GetWindow()->GetHeight() / 1.25f), glm::vec2(1500.0f, 750.0f));
		m_AverageBlock->InitialzeBlock(m_UIManager, m_ElementCount, "Average");
		m_AverageBlock->SetElementIndex(m_ElementCount);
		m_AverageBlock->SetDisableEvents(true);
		m_AverageBlock->SetBlockText("1900W");
		m_ElementCount++;
		m_UIManager->PushUIElement(m_AverageBlock);
		m_UsageGrid->AddElement(m_AverageBlock);

		m_PeakBlock = CreateRef<UIBlock>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2.0f) - 256, Application::Get().GetWindow()->GetHeight() / 1.25f), glm::vec2(1500.0f, 750.0f));
		m_PeakBlock->InitialzeBlock(m_UIManager, m_ElementCount, "Peak");
		m_PeakBlock->SetElementIndex(m_ElementCount);
		m_PeakBlock->SetDisableEvents(true);
		m_PeakBlock->SetBlockText("3200W");
		m_ElementCount++;
		m_UIManager->PushUIElement(m_PeakBlock);
		m_UsageGrid->AddElement(m_PeakBlock);

		m_TodayBlock = CreateRef<UIBlock>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2.0f) - 256, Application::Get().GetWindow()->GetHeight() / 1.25f), glm::vec2(1500.0f, 750.0f));
		m_TodayBlock->InitialzeBlock(m_UIManager, m_ElementCount, "Today");
		m_TodayBlock->SetElementIndex(m_ElementCount);
		m_TodayBlock->SetDisableEvents(true);
		m_TodayBlock->SetBlockText("45.2kWh");
		m_ElementCount++;
		m_UIManager->PushUIElement(m_TodayBlock);
		m_UsageGrid->AddElement(m_TodayBlock);

		// Parse Test
		m_BuildingData = new BuildingJSONData();
		m_Temperature = m_BuildingData->Temperature;
		m_Humidity = m_BuildingData->Humidity;

		for (size_t i = 0; i < 4; i++)
		{
			m_BuildingData->Devices.push_back(DeviceJSONData(reader.GetData()->Devices[i].Name));
		}

		UpdateData();
	}

	void RuntimeLayer::OnDetach()
	{

	}

	void RuntimeLayer::OnUpdate(float deltaTime)
	{
		// Check for updates
		if (m_Client->GetData()->Modified)
		{
			Debug::LogInfo("Data Updating...");
			m_Client->GetData()->Modified = false;
			Debug::LogInfo(m_Client->GetData()->Output);
			JSONParser::Parse(m_BuildingData, m_Client->GetData()->Output);

			if (m_BuildingData)
			{
				m_Temperature = m_BuildingData->Temperature;
				m_Humidity = m_BuildingData->Humidity;

				// Setup Recs
				for (int i = 0; i < m_BuildingData->Recommendations.size(); i++)
				{
					Ref<UIRecommendation> rec = CreateRef<UIRecommendation>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2.0f), Application::Get().GetWindow()->GetHeight() / 1.65f), glm::vec2(500.0f));
					RecomendationInformation info;
					info.DeviceTitle = m_BuildingData->Recommendations[i].Name;
					info.MLReason = m_BuildingData->Recommendations[i].MLReason;
					info.TurnOn = m_BuildingData->Recommendations[i].TurnOn;
					rec->Initialize(m_UIManager, m_ElementCount, this, info);
					m_ElementCount++;
					rec->SetDisableEvents(true);
					m_ReccomendationGrid->AddElement(rec);
					m_UIManager->PushUIElement(rec);
					m_Recommendations.push_back(rec.get());
				}
			}
		}

		if (m_Recommendations.empty())
			m_NoReccomendationLabel->SetText("All Systems Optimal");
		else
			m_NoReccomendationLabel->SetText("");

		// Setup Data
		// Get current time as time_t object
		std::time_t currentTime = std::time(nullptr);

		// Convert time_t to tm structure for local time
		std::tm localTime;
		localtime_s(&localTime, &currentTime);

		m_TimeOfYear.Year = localTime.tm_year + 1900;
		m_TimeOfYear.Month = localTime.tm_mon + 1;
		m_TimeOfYear.Day = localTime.tm_mday;
		m_TimeOfYear.Hour = localTime.tm_hour;
		m_TimeOfYear.Minute = localTime.tm_min;
		m_TimeOfYear.Second = localTime.tm_sec;

		//m_Timestamp->SetText(m_TimeOfYear.GetDate());

		std::ostringstream tempStream;
		tempStream << std::fixed << std::setprecision(2) << m_Temperature << "C"; // TODO(Figure out Deg symbol)
		//m_TemperatureLabel->SetText(tempStream.str());

		std::ostringstream humStream;
		humStream << std::fixed << std::setprecision(2) << m_Humidity << "%";
		//m_HumidityLabel->SetText(humStream.str());

		m_TemperatureBlock->SetBlockText(tempStream.str());
		m_HumidityBlock->SetBlockText(humStream.str());
		m_UIManager->UpdateElements(deltaTime);
	}

	void RuntimeLayer::OnImGuiRender()
	{
		static bool dockspaceOpen = true;
		static bool opt_fullscreen_persistant = true;
		bool opt_fullscreen = opt_fullscreen_persistant;
		static ImGuiDockNodeFlags dockspace_flags = ImGuiDockNodeFlags_None;

		// We are using the ImGuiWindowFlags_NoDocking flag to make the parent window not dockable into,
		// because it would be confusing to have two docking targets within each others.
		ImGuiWindowFlags window_flags = ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoDocking;
		if (opt_fullscreen)
		{
			ImGuiViewport* viewport = ImGui::GetMainViewport();
			ImGui::SetNextWindowPos(viewport->Pos);
			ImGui::SetNextWindowSize(viewport->Size);
			ImGui::SetNextWindowViewport(viewport->ID);
			ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
			ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
			window_flags |= ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove;
			window_flags |= ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;
		}

		if (dockspace_flags & ImGuiDockNodeFlags_PassthruCentralNode)
			window_flags |= ImGuiWindowFlags_NoBackground;

		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
		ImGui::Begin("DockSpace Demo", &dockspaceOpen, window_flags);
		ImGui::PopStyleVar();

		if (opt_fullscreen)
			ImGui::PopStyleVar(2);

		// DockSpace
		ImGuiIO& io = ImGui::GetIO();
		ImGuiStyle& style = ImGui::GetStyle();
		float minWinSizeX = style.WindowMinSize.x;
		style.WindowMinSize.x = 370.0f;

		if (io.ConfigFlags & ImGuiConfigFlags_DockingEnable)
		{
			ImGuiID dockspace_id = ImGui::GetID("MyDockSpace");
			ImGui::DockSpace(dockspace_id, ImVec2(0.0f, 0.0f), dockspace_flags);
		}

		style.WindowMinSize.x = minWinSizeX;

		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2{ 0, 0 });
		{

			ImGui::Begin("Viewport");
			auto viewportMinRegion = ImGui::GetWindowContentRegionMin();
			auto viewportMaxRegion = ImGui::GetWindowContentRegionMax();
			auto viewportOffset = ImGui::GetWindowPos();
			m_ViewportBounds[0] = { viewportMinRegion.x + viewportOffset.x, viewportMinRegion.y + viewportOffset.y };
			m_ViewportBounds[1] = { viewportMaxRegion.x + viewportOffset.x, viewportMaxRegion.y + viewportOffset.y };

			ImVec2 viewportPanelSize = ImGui::GetContentRegionAvail();
			m_ViewportSize = { viewportPanelSize.x, viewportPanelSize.y };

			ImVec2 viewportPanelPosition = ImGui::GetWindowPos();
			m_ViewportPosition = { viewportPanelPosition.x, viewportPanelPosition.y };

			uint32_t textureID = Application::Get().GetFramebuffer()->GetColorAttachmentRendererID(0);
			ImGui::Image((void*)textureID, ImVec2{ m_ViewportSize.x, m_ViewportSize.y }, ImVec2{ 0, 1 }, ImVec2{ 1, 0 });

			ImGui::End();
		}

		/*ImGui::Begin("Edit Grid Container");

		int idCount = 0;
		for (auto element : m_UIManager->GetUIElements())
		{
			if (element)
			{
				if (element->GetType() == ElementType::Grid)
				{
					UIGridContainer* grid = dynamic_cast<UIGridContainer*>(element.get());
					ImGui::PushID(idCount + 1463643755256);
					glm::vec2 pos = element->GetPosition();
					if (ImGui::DragFloat2("Position", &pos[0], 1.0f))
					{
						element->SetPosition(pos);
					}

					int columns = (int)grid->GetColumns();
					if (ImGui::DragInt("Columns", &columns, 1.0f))
					{
						grid->SetColumns((uint32_t)columns);
					}

					int step = (int)grid->GetMaxStep();
					if (ImGui::DragInt("Max Step", &step, 1.0f))
					{
						grid->SetMaxStep((uint32_t)step);
					}

					int maxSize = (int)grid->GetMaxSize();
					if (ImGui::DragInt("Max Size", &maxSize, 1.0f))
					{
						grid->SetMaxSize((uint32_t)maxSize);
					}

					ImGui::PopID();
					idCount++;
				}
			}
		}

		ImGui::End();*/

		//ImGui::Begin("N8N Controller");

		//if (ImGui::Button("Test N8N"))
		//{
		//	UpdateData();
		//}

		//ImGui::End();
	}

	void RuntimeLayer::OnRender()
	{
		if (FramebufferSpecification spec = Application::Get().GetFramebuffer()->GetSpecification();
			m_ViewportSize.x > 0.0f && m_ViewportSize.y > 0.0f && // zero sized framebuffer is invalid
			(spec.Width != m_ViewportSize.x || spec.Height != m_ViewportSize.y))
		{
			Application::Get().GetFramebuffer()->Resize((uint32_t)m_ViewportSize.x, (uint32_t)m_ViewportSize.y);
		}

		Application::Get().GetFramebuffer()->Bind();
		glClearColor(0.8f, 0.8f, 0.8f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		Application::Get().GetFramebuffer()->ClearAttachment(1, -1);
		m_UIManager->RenderElements();

		// Mouse Picking
		auto [mx, my] = ImGui::GetMousePos();
		mx -= m_ViewportBounds[0].x;
		my -= m_ViewportBounds[0].y;
		glm::vec2 viewportSize = m_ViewportBounds[1] - m_ViewportBounds[0];
		my = viewportSize.y - my;
		int mouseX = (int)mx;
		int mouseY = (int)my;

		if (mouseX >= 0 && mouseY >= 0 && mouseX < (int)viewportSize.x && mouseY < (int)viewportSize.y)
		{
			if (m_HoveredElement)
				m_HoveredElement->SetIsHovered(false);

			int pixelData = -1;
			pixelData = Application::Get().GetFramebuffer()->ReadPixel(1, mouseX, mouseY);

			if (pixelData > -1)
			{
				Ref<UIElement> element = m_UIManager->GetElementByIndex(pixelData);

				if (element)
				{
					if (element->GetParentIndex() != -1)
					{
						m_HoveredElement = m_UIManager->GetElementByIndex(element->GetParentIndex());
						if (m_HoveredElement)
						{
							m_HoveredElement->SetIsHovered(true);

							if (!m_HoverSoundPlayed && !m_HoveredElement->GetDisableEvents())
							{
								m_HoverSoundPlayed = true;
								m_HoverSource->Play(glm::vec3(0.0f));
							}
						}
					}
					else
					{
						m_HoveredElement = element;
						m_HoveredElement->SetIsHovered(true);

						if (!m_HoverSoundPlayed && !m_HoveredElement->GetDisableEvents())
						{
							m_HoverSoundPlayed = true;
							m_HoverSource->Play(glm::vec3(0.0f));
						}
					}
				}
			}
			else
			{
				m_HoverSoundPlayed = false;
				m_HoveredElement = nullptr;
			}
		}

		//m_ElementPreview->SetIsHidden(!m_ElementPreviewOpened);

		Application::Get().GetFramebuffer()->Unbind();
	}

	void RuntimeLayer::OnEvent(Event& e)
	{
		EventDispatcher dispatcher(e);
		dispatcher.Dispatch<WindowResizeEvent>(HENG_BIND_EVENT_FN(RuntimeLayer::OnWindowResize));
		dispatcher.Dispatch<KeyPressedEvent>(HENG_BIND_EVENT_FN(RuntimeLayer::OnKeyPressed));
		dispatcher.Dispatch<MouseButtonPressedEvent>(HENG_BIND_EVENT_FN(RuntimeLayer::OnMouseButtonPressed));
	}

	void RuntimeLayer::AddRandomDevice()
	{
		DeviceType deviceType = (DeviceType)Random::GetRandomInt(0, 2);

		DeviceProperties properties;

		//switch (deviceType)
		//{
		//	case DeviceType::Light:
		//	{
		//		m_LightCount++;
		//		properties.Name = "Light" + std::to_string(m_LightCount);
		//		properties.Type = DeviceType::Light;
		//		break;
		//	}
		//	case DeviceType::Camera:
		//	{
		//		m_CameraCount++;
		//		properties.Name = "Cam" + std::to_string(m_CameraCount);
		//		properties.Type = DeviceType::Camera;
		//		break;
		//	}
		//	case DeviceType::Door:
		//	{
		//		m_DoorCount++;
		//		properties.Name = "Door" + std::to_string(m_DoorCount);
		//		properties.Type = DeviceType::Door;
		//		break;
		//	}
		//	default:
		//		break;
		//}

		Ref<UIDevice> container = CreateRef<UIDevice>(glm::vec2(0.0f), glm::vec2(0.5f));
		container->InitialzeDevice(properties, m_UIManager, m_ElementCount);
		m_UIManager->PushUIElement(container);

		for (auto element2 : m_UIManager->GetUIElements())
		{
			if (element2->GetType() == ElementType::Grid)
			{
				UIGridContainer* grid = dynamic_cast<UIGridContainer*>(element2.get());
				grid->AddElement(container);
			}
		}
	}

	void RuntimeLayer::UpdateData()
	{
		// Write JSON
		m_BuildingData->TimeStamp = m_TimeOfYear.GetDate();

		for (int i = 0; i < m_Devices.size(); i++)
		{
			m_BuildingData->Devices[i].Name = m_Devices[i]->GetDeviceProperties().Name;
			m_BuildingData->Devices[i].IsOn = m_Devices[i]->GetDeviceProperties().IsOn;
		}

		std::string jsonData = JSONParser::Write(m_BuildingData);
		HttpClient::SendTON8N(jsonData);

		m_Client->GetDashboard();
	}

	bool RuntimeLayer::OnWindowResize(WindowResizeEvent& e)
	{
		//m_ConditionGrid->SetPosition(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2.0f) - 256, Application::Get().GetWindow()->GetHeight() / 1.25f));
		//m_ProgramTitle->SetPosition(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2.0f), Application::Get().GetWindow()->GetHeight() / 1.1f));
		//m_ElementPreview->SetPosition(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2.0f), Application::Get().GetWindow()->GetHeight() / 2.0f));
		//m_AddDeviceButton->SetPosition(glm::vec2(Application::Get().GetWindow()->GetWidth() / 4.0f, Application::Get().GetWindow()->GetHeight() / 10.0f));

		GLFWmonitor* monitor = glfwGetPrimaryMonitor();
		const GLFWvidmode* mode = glfwGetVideoMode(monitor);

		int winWidth, winHeight;
		glfwGetWindowSize(Application::Get().GetWindow()->GetWindow(), &winWidth, &winHeight);

		// Normalize based on the monitor size
		float widthRatio = (float)winWidth / (float)mode->width;
		float heightRatio = (float)winHeight / (float)mode->height;

		// If you want a single 0–1 "scale" value:
		float windowScale = (widthRatio + heightRatio) * 0.5f;

		//m_ProgramTitle->SetSize(glm::vec2(1000.0f) * windowScale);
		//m_ElementPreview->SetSize(glm::vec2(5000, 7500) * windowScale);
		//m_AddDeviceButton->SetSize(glm::vec2(1000.0f) * windowScale);

		// TODO(Jeff): Figure out scaling
		//for (auto element : m_UIManager->GetUIElements())
		//{
		//	if(element->GetParentIndex() > -1)
		//		element->SetLocalPosition(element->GetLocalPosition() * windowScale);
		//}

		//for (auto element : m_UIManager->GetUIElements())
		//{
		//	element->SetSize(element->GetLocalSize() * windowScale);
		//}

		return true;
	}

	bool RuntimeLayer::OnKeyPressed(KeyPressedEvent& e)
	{
		if (e.GetRepeatCount() > 0)
			return false;

		bool control = Input::IsKeyDown(HENG_KEY_LEFT_CONTROL) || Input::IsKeyDown(HENG_KEY_RIGHT_CONTROL);
		bool shift = Input::IsKeyDown(HENG_KEY_LEFT_SHIFT) || Input::IsKeyDown(HENG_KEY_RIGHT_SHIFT);
		bool alt = Input::IsKeyDown(HENG_KEY_LEFT_ALT) || Input::IsKeyDown(HENG_KEY_RIGHT_ALT);

		if (Input::IsKeyDown(HENG_KEY_F4) && alt)
			exit(0);
	}

	bool RuntimeLayer::OnMouseButtonPressed(MouseButtonPressedEvent& e)
	{
		if (e.GetMouseButton() == MouseCode::Button0)
		{
			if (m_HoveredElement)
			{
				m_SelectedElement = m_HoveredElement;

				switch (m_SelectedElement->GetType())
				{
				case ElementType::Device:
				{
					m_ElementPreviewOpened = true;
					m_SelectSource->Play(glm::vec3(0.0f));

					UIDevice* device = dynamic_cast<UIDevice*>(m_SelectedElement.get());
					break;
				}
				case ElementType::Button:
				{
					m_SelectSource->Play(glm::vec3(0.0f));
					UIButton* button = dynamic_cast<UIButton*>(m_SelectedElement.get());
					button->OnPressed();
					break;
				}
				case ElementType::Toggle:
				{
					m_SelectSource->Play(glm::vec3(0.0f));
					UIToggle* toggle = dynamic_cast<UIToggle*>(m_SelectedElement.get());
					toggle->OnPressed();
					break;
				}
				case ElementType::ImageButton:
				{
					m_SelectSource->Play(glm::vec3(0.0f));
					UIImageButton* imageButton = dynamic_cast<UIImageButton*>(m_SelectedElement.get());
					imageButton->OnImagePressed();
					break;
				}
				default:
					break;
				}
				m_SelectedElement->SetIsPressed(true);
			}
			else
			{
				m_ElementPreviewOpened = false;
				m_SelectedElement = nullptr;
			}
		}

		return false;
	}

	void RuntimeLayer::RemoveRecommendation(UIRecommendation* recommendation)
	{
		m_UIManager->RemoveElement(recommendation);
		m_Recommendations.erase(std::remove(m_Recommendations.begin(), m_Recommendations.end(), recommendation), m_Recommendations.end());
	}

	void RuntimeLayer::LoadUI()
	{
		YAML::Node data;
		try
		{
			data = YAML::LoadFile("Resources/Saves/Test.ui");
		}
		catch (YAML::ParserException e)
		{
			return;
		}

		auto elements = data["Elements"];

		// Load all non-grid elements
		uint32_t numberOfElements = SaveSystem::LoadValue<int>(elements, "NumberOfElements");

		for (int i = 0; i < numberOfElements; i++)
		{
			std::string indexValue = std::to_string(i) + "]";
			ElementType type = (ElementType)SaveSystem::LoadValue<int>(elements, "ElementType[" + indexValue);
			UUID elementID = SaveSystem::LoadValue<UUID>(elements, "ElementID[" + indexValue);
			glm::vec2 position = SaveSystem::LoadValue<glm::vec2>(elements, "ElementPosition[" + indexValue);
			glm::vec2 size = SaveSystem::LoadValue<glm::vec2>(elements, "ElementSize[" + indexValue);

			switch (type)
			{
			case HomeEnergy::ElementType::Button:
			{
				break;
			}
			case HomeEnergy::ElementType::Image:
			{
				m_UIManager->PushUIElement(CreateRef<UIImage>(position, size, elementID));
				break;
			}
			case HomeEnergy::ElementType::Text:
			{
				m_UIManager->PushUIElement(CreateRef<UILabel>(position, size, elementID));
				break;
			}
			default:
				break;
			}
		}

		// Load all grid elements
		uint32_t numberOfGrids = SaveSystem::LoadValue<int>(elements, "NumberOfGrids");

		for (int i = 0; i < numberOfGrids; i++)
		{
			std::string indexValue = std::to_string(i) + "]";
			ElementType type = (ElementType)SaveSystem::LoadValue<int>(elements, "GridType[" + indexValue);
			UUID elementID = SaveSystem::LoadValue<UUID>(elements, "GridID[" + indexValue);
			glm::vec2 position = SaveSystem::LoadValue<glm::vec2>(elements, "GridPosition[" + indexValue);
			glm::vec2 size = SaveSystem::LoadValue<glm::vec2>(elements, "GridSize[" + indexValue);
			int columns = SaveSystem::LoadValue<int>(elements, "GridColumns[" + indexValue);
			int maxStep = SaveSystem::LoadValue<int>(elements, "GridMaxStep[" + indexValue);
			int maxSize = SaveSystem::LoadValue<int>(elements, "GridMaxSize[" + indexValue);
			int numberOfChildren = SaveSystem::LoadValue<int>(elements, "GridNumberOfChildren[" + indexValue);

			Ref<UIGridContainer> grid = CreateRef<UIGridContainer>(position, size, elementID);
			grid->SetColumns(columns);
			grid->SetMaxStep(maxStep);
			grid->SetMaxSize(maxSize);

			// TODO(Jeff): Optimize this
			for (int i = 0; i < numberOfChildren; i++)
			{
				std::string childIndexValue = std::to_string(i) + "]";
				UUID childElementID = SaveSystem::LoadValue<UUID>(elements, "ChildID[" + childIndexValue);

				for (auto element : m_UIManager->GetUIElements())
				{
					if (element->GetElementID() == childElementID)
					{
						grid->AddElement(element);
						break;
					}
				}
			}

			grid->SetElementIndex(m_ElementCount);
			m_ElementCount++;
			m_UIManager->PushUIElement(grid);
		}
	}

	void RuntimeLayer::SaveUI()
	{
		// TODO(Jeff): Figure out better way to handle containers 
		YAML::Emitter out;
		out << YAML::BeginMap; // Root
		out << YAML::Key << "Elements" << YAML::Value;

		out << YAML::BeginMap; // Elements

		int nonGridCount = 0;
		for (auto element : m_UIManager->GetUIElements())
		{
			// Save all but Grids
			if (element->GetType() != ElementType::Grid)
			{
				nonGridCount++;
			}
		}

		SaveSystem::SaveValue(out, "NumberOfElements", nonGridCount);

		int count = 0;
		for (auto element : m_UIManager->GetUIElements())
		{
			// Save all but Grids
			if (element->GetType() != ElementType::Grid)
			{
				std::string indexValue = std::to_string(count) + "]";
				SaveSystem::SaveValue(out, "ElementType[" + indexValue, (int)element->GetType());
				SaveSystem::SaveValue(out, "ElementID[" + indexValue, element->GetElementID());
				SaveSystem::SaveValue(out, "ElementPosition[" + indexValue, element->GetPosition());
				SaveSystem::SaveValue(out, "ElementSize[" + indexValue, element->GetSize());
				count++;
			}
		}

		int gridCount = 0;
		for (auto element : m_UIManager->GetUIElements())
		{
			// Save all but Grids
			if (element->GetType() == ElementType::Grid)
			{
				gridCount++;
			}
		}

		SaveSystem::SaveValue(out, "NumberOfGrids", gridCount);

		count = 0;
		for (auto element : m_UIManager->GetUIElements())
		{
			// Save Grids
			if (element->GetType() == ElementType::Grid)
			{
				UIGridContainer* grid = dynamic_cast<UIGridContainer*>(element.get());
				std::string indexValue = std::to_string(count) + "]";
				SaveSystem::SaveValue(out, "GridType[" + indexValue, (int)element->GetType());
				SaveSystem::SaveValue(out, "GridID[" + indexValue, element->GetElementID());
				SaveSystem::SaveValue(out, "GridPosition[" + indexValue, element->GetPosition());
				SaveSystem::SaveValue(out, "GridSize[" + indexValue, element->GetSize());
				SaveSystem::SaveValue(out, "GridColumns[" + indexValue, grid->GetColumns());
				SaveSystem::SaveValue(out, "GridMaxStep[" + indexValue, grid->GetMaxStep());
				SaveSystem::SaveValue(out, "GridMaxSize[" + indexValue, grid->GetMaxSize());
				SaveSystem::SaveValue(out, "GridNumberOfChildren[" + indexValue, (int)grid->GetChildren().size());

				// Save Children IDs
				for (int i = 0; i < grid->GetChildren().size(); i++)
				{
					std::string childIndexValue = std::to_string(i) + "]";
					SaveSystem::SaveValue(out, "ChildID[" + childIndexValue, grid->GetChildren()[i]->GetElementID());
				}

				count++;
			}
		}

		out << YAML::EndMap; // Elements

		out << YAML::EndMap; // Root

		std::ofstream fout("Resources/Saves/Test.ui");
		fout << out.c_str();
	}

	void RuntimeLayer::ApplyRecommendation(UIRecommendation* recommendation)
	{
		for (int i = 0; i < m_Devices.size(); i++)
		{
			if (m_Devices[i]->GetDeviceProperties().Name == recommendation->GetRecomendationInformation().DeviceTitle)
			{
				m_Devices[i]->GetDeviceProperties().IsOn = recommendation->GetRecomendationInformation().TurnOn;
			}
		}

		recommendation->SetIsDisabled(true);

		RemoveRecommendation(recommendation);
	}

	void RuntimeLayer::IgnoreRecommendation(UIRecommendation* recommendation)
	{
		recommendation->SetIsDisabled(true);

		RemoveRecommendation(recommendation);
	}
}