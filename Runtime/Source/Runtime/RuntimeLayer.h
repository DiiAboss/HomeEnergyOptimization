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
	class UIButton;
	class UIToggle;
	class UILabel;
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

		void LoadUI();
		void SaveUI();

	protected:

		void AddRandomDevice();

		void UpdateData();

		bool OnWindowResize(WindowResizeEvent& e);
		bool OnKeyPressed(KeyPressedEvent& e);
		bool OnMouseButtonPressed(MouseButtonPressedEvent& e);

		Ref<UIManager> m_UIManager;
		Ref<UIElement> m_HoveredElement;
		Ref<UIElement> m_SelectedElement;
		Ref<UIGridContainer> m_Grid;
		Ref<UILabel> m_ProgramTitle;
		Ref<UIButton> m_AddDeviceButton;
		Ref<UIToggle> m_AddDeviceToggle;

		bool m_ElementPreviewOpened = false;
		Ref<UIDevicePreview> m_ElementPreview;

		glm::vec2 m_ViewportSize = {};
		glm::vec2 m_ViewportPosition;
		glm::vec2 m_ViewportBounds[2];

		int m_ElementCount = 0;

		// Global Building
		TimeOfYear m_TimeOfYear;
		float m_Temperature = 22.4f;
		float m_Humidity = 75.3f;

		Ref<UILabel> m_BuildingTitle;
		Ref<UILabel> m_Timestamp;
		Ref<UILabel> m_TemperatureLabel;
		Ref<UILabel> m_HumidityLabel;

		BuildingJSONData* m_BuildingData;

		// Webhook testing
		int m_ResponseCount = 0;

		Ref<HttpClient> m_Client;

		// Sound
		bool m_HoverSoundPlayed = false;
		Ref<SoundSource> m_SelectSource;
		Ref<SoundSource> m_HoverSource;
		Ref<Sound> m_SelectSound;
		Ref<Sound> m_HoverSound;
	};
}

