#include "UIManager.h"

#include "UIElement.h"
#include "Engine/Renderer/Shader.h"

namespace HomeEnergy
{
	UIManager::UIManager()
	{
		m_UIShader = CreateRef<Shader>("Editor/Resources/Shaders/basic.vert", "Editor/Resources/Shaders/basic.frag");
	}

	void UIManager::PushUIElement(Ref<UIElement> element)
	{
		m_Elements.push_back(element);
	}

	Ref<UIElement> UIManager::GetUIElement(int index)
	{
		return m_Elements[index];
	}

	void UIManager::UpdateElements()
	{
		for (auto element : m_Elements)
		{
			element->Update();
		}
	}

	void UIManager::RenderElements()
	{
		for (auto element : m_Elements)
		{
			element->Render(m_UIShader);
		}
	}
}