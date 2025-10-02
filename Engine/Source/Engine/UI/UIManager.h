#pragma once
#include "HomeEnergy.h"

namespace HomeEnergy
{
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
		void RenderElements();

	private:
		std::vector<Ref<UIElement>> m_Elements;

		Ref<Shader> m_UIShader;
	};
}