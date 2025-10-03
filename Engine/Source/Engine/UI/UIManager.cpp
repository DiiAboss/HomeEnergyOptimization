#include "UIManager.h"

#include "UIElement.h"
#include "Engine/Core/Window.h"
#include "Engine/Renderer/Shader.h"

#include <glad/glad.h>
#include <Engine/Renderer/Font.h>

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace HomeEnergy
{
	UIManager::UIManager()
	{
		m_UIShader = CreateRef<Shader>("Resources/Shaders/basic.vert", "Resources/Shaders/basic.frag");
		m_TextShader = CreateRef<Shader>("Resources/Shaders/text.vert", "Resources/Shaders/text.frag");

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
		glm::mat4 projection = glm::ortho(0.0f, (float)Application::Get().GetWindow()->GetWidth(), 0.0f, (float)Application::Get().GetWindow()->GetHeight());

		for (auto element : m_Elements)
		{
			switch (element->GetType())
			{
				case ElementType::Button:
				{
					m_UIShader->Use();
					m_UIShader->SetUniformMat4x4("uProjection", projection);
					element->Render(m_UIShader);
					break;
				}
				case ElementType::Image:
				{
					m_UIShader->Use();
					m_UIShader->SetUniformMat4x4("uProjection", projection);
					element->Render(m_UIShader);
					break;
				}
				case ElementType::Text:
				{
					m_TextShader->Use();
					m_TextShader->SetUniformMat4x4("uProjection", projection);
					element->Render(m_TextShader);
					break;
				}
				default:
					break;
			}
			element->Render(m_UIShader);
		}
	}
}