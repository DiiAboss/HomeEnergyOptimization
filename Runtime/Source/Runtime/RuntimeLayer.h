#pragma once
#include "Engine/Core/Layer.h"
#include <Engine/UI/UIManager.h>
#include <Engine/Events/KeyEvent.h>
#include <Engine/Events/MouseEvent.h>

namespace HomeEnergy
{
	struct TimeOfYear
	{
		int Year;
		int Month;
		int Day;
		int Hour;
		int Minute;
		int Second;
	
		std::string GetDate()
		{
			return std::to_string(Year) + "-" + std::to_string(Month) + "-" + std::to_string(Day) + " " + std::to_string(Hour) + ":" + std::to_string(Minute) + ":" + std::to_string(Second);
		}
	};

	class UIGridContainer;
	class UIDevicePreview;
	class UIImage;
	class UIButton;
	class UIImageButton;
	class UIBlock;
	class UIToggle;
	class UILabel;
	class UIGraph;
	class UIRecommendation;
	class UIDevice;
	class SoundSource;
	class Sound;
	class BuildingJSONData;
	class HttpClient;
	class RuntimeLayer : public Layer
	{
	public:
		RuntimeLayer(std::string name);

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnUpdate(float deltaTime) override;
		virtual void OnImGuiRender() override;
		virtual void OnRender() override;
		virtual void OnEvent(Event& e) override;

		void ApplyRecommendation(UIRecommendation* recommendation);
		void IgnoreRecommendation(UIRecommendation* recommendation);

	protected:

		void AddRandomDevice();

		void UpdateData();

		bool OnWindowResize(WindowResizeEvent& e);
		bool OnKeyPressed(KeyPressedEvent& e);
		bool OnMouseButtonPressed(MouseButtonPressedEvent& e);

		void RemoveRecommendation(Ref<UIRecommendation> recommendation);

		Ref<UIManager> m_UIManager;
		Ref<UIElement> m_HoveredElement;
		Ref<UIElement> m_SelectedElement;

		bool m_ElementPreviewOpened = false;
		Ref<UIDevicePreview> m_ElementPreview;

		glm::vec2 m_ViewportSize = {};
		glm::vec2 m_ViewportPosition;
		glm::vec2 m_ViewportBounds[2];

		int m_ElementCount = 0;

		std::vector<glm::vec3> m_PieChartColors;

		// Global Building
		TimeOfYear m_TimeOfYear;
		float m_Temperature = 22.4f;
		float m_Humidity = 75.3f;

		float m_CurrentPower = 0.0f;
		float m_AveragePower = 0.0f;
		float m_PeakPower = 0.0f;
		float m_TodayPower = 0.0f;

		float m_ThisMonthPower = 0.0f;
		float m_LastMonthPower = 0.0f;
		float m_LastLastMonthPower = 0.0f;

		Ref<UILabel> m_ProgramTitle;
		Ref<UIImage> m_ProgramBG;
		Ref<UIImageButton> m_RefreshButton;
		Ref<UIImageButton> m_SettingsButton;
		Ref<UIImageButton> m_ExitButton;

		// Conditions
		Ref<UIImage> m_ConditionBG;
		Ref<UILabel> m_ConditionTitle;
		Ref<UIGridContainer> m_ConditionGrid;
		Ref<UIBlock> m_TemperatureBlock;
		Ref<UIBlock> m_HumidityBlock;
		Ref<UIBlock> m_PowerBlock;
		Ref<UIBlock> m_OccupancyBlock;

		// Recomendations
		Ref<UIImage> m_RecommendationBG;
		Ref<UILabel> m_RecommendationTitle;
		Ref<UIGridContainer> m_ReccomendationGrid;
		Ref<UILabel> m_NoReccomendationLabel;
		std::vector< Ref<UIRecommendation>> m_Recommendations;
		Ref<UIButton> m_ApplyAllButton;
		Ref<UIButton> m_IgnoreAllButton;

		// Devices
		Ref<UIImage> m_DeviceBG;
		Ref<UILabel> m_DeviceTitle;
		Ref<UIGridContainer> m_DeviceGrid;
		std::vector<Ref<UIDevice>> m_Devices;

		// Power Usage
		Ref<UIImage> m_UsageBG;
		Ref<UILabel> m_UsageTitle;
		Ref<UIGridContainer> m_UsageGrid;
		Ref<UIBlock> m_CurrentBlock;
		Ref<UIBlock> m_AverageBlock;
		Ref<UIBlock> m_PeakBlock;
		Ref<UIBlock> m_TodayBlock;
		Ref<UIImageButton> m_MiniBarGraph;
		Ref<UIImageButton> m_MiniPieChart;

		bool m_ShowBarGraph = false;
		bool m_ShowPieChart = false;
		Ref<UIGraph> m_LargeBarGraph;
		Ref<UIGraph> m_LargePieChart;

		BuildingJSONData* m_BuildingData;

		// Webhook testing
		int m_ResponseCount = 0;

		Ref<HttpClient> m_Client;

		// Sound
		bool m_HoverSoundPlayed = false;
		Ref<SoundSource> m_SelectSource;
		//Ref<SoundSource> m_HoverSource;
		Ref<Sound> m_SelectSound;
		//Ref<Sound> m_HoverSound;

		// Timer
		float m_RefreshTime = 30.0f; // Update every 30 seconds
		float m_RefreshTimer = 0.0f;
	};
}

