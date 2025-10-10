#pragma once
#include "Engine/Core/Layer.h"
#include <Engine/UI/UIManager.h>

namespace HomeEnergy
{
	enum class DeviceType
	{
		Light = 0,
		Camera,
		Door,
	};

	class UIGridContainer;
	class RuntimeLayer : public Layer
	{
	public:
		RuntimeLayer(std::string name);

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnUpdate() override;
		virtual void OnImGuiRender() override;
		virtual void OnRender() override;

		void LoadUI();
		void SaveUI();

	protected:
		Ref<UIManager> m_UIManager;
		Ref<UIElement> m_HoveredElement;
		Ref<UIElement> m_SelectedElement;
		Ref<UIGridContainer> m_Grid;

		// Device Settings
		std::string m_DeviceName = "";
		DeviceType m_DeviceType = DeviceType::Light;

		glm::vec2 m_ViewportSize = {};
		glm::vec2 m_ViewportPosition;
		glm::vec2 m_ViewportBounds[2];

		int m_ElementCount = 0;
	};
}

