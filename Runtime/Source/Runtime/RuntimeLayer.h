#pragma once
#include "Engine/Core/Layer.h"
#include <Engine/UI/UIManager.h>
#include <Engine/Events/KeyEvent.h>
#include <Engine/Events/MouseEvent.h>

namespace HomeEnergy
{
	class UIGridContainer;
	class UIDevicePreview;
	class UIButton;
	class UILabel;
	class SoundSource;
	class Sound;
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

		bool OnWindowResize(WindowResizeEvent& e);
		bool OnKeyPressed(KeyPressedEvent& e);
		bool OnMouseButtonPressed(MouseButtonPressedEvent& e);

		Ref<UIManager> m_UIManager;
		Ref<UIElement> m_HoveredElement;
		Ref<UIElement> m_SelectedElement;
		Ref<UIGridContainer> m_Grid;
		Ref<UILabel> m_ProgramTitle;
		Ref<UIButton> m_AddDeviceButton;

		bool m_ElementPreviewOpened = false;
		Ref<UIDevicePreview> m_ElementPreview;

		glm::vec2 m_ViewportSize = {};
		glm::vec2 m_ViewportPosition;
		glm::vec2 m_ViewportBounds[2];

		int m_ElementCount = 0;

		// Devices
		int m_LightCount = 0;
		int m_CameraCount = 0;
		int m_DoorCount = 0;

		// Webhook testing
		int m_ResponseCount = 0;

		// Sound
		Ref<SoundSource> m_SoundSource;
		Ref<Sound> m_SelectSound;
	};
}

