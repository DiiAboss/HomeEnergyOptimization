#pragma once
#include "HomeEnergy.h"
#include <glm/glm.hpp>

namespace HomeEnergy
{
	enum class DeviceType
	{
		Light = 0,
		Camera,
		Door,
	};

	class Shader;
	class UIElement;
	class UIManager
	{
	public:
		UIManager();

		void PushUIElement(Ref<UIElement> element);
		Ref<UIElement> GetUIElement(int index);

		std::vector<Ref<UIElement>>& GetUIElements() { return m_Elements; }

		void UpdateElements();
		void RenderElements(Ref<UIElement> hoveredElement);

		void RemoveElement(Ref<UIElement> element);

		Ref<UIElement> GetElementByIndex(int elementIndex);

		Ref<Shader> GetUIShader() { return m_UIShader; }

	private:
		std::vector<Ref<UIElement>> m_Elements;

		Ref<Shader> m_UIShader;
		Ref<Shader> m_TextShader;
	};
}