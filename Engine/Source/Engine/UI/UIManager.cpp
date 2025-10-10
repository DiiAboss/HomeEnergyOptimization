#include "UIManager.h"

#include "UIElement.h"
#include "Engine/Core/Window.h"
#include "Engine/Renderer/Shader.h"

#include <glad/glad.h>
#include <Engine/Renderer/Font.h>
#include <Engine/Renderer/Framebuffer.h>

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Engine/UI/Elements/UIImage.h"
#include "Engine/UI/Elements/UILabel.h"
#include "Engine/UI/Elements/UIContainer.h"
#include "Engine/UI/Elements/UIGridContainer.h"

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

	void UIManager::RenderElements(Ref<UIElement> hoveredElement)
	{
		glm::mat4 projection = glm::ortho(0.0f, (float)Application::Get().GetFramebuffer()->GetSpecification().Width, 0.0f, (float)Application::Get().GetFramebuffer()->GetSpecification().Height);

		for (auto element : m_Elements)
		{
			switch (element->GetType())
			{
				case ElementType::Button:
				{
					m_UIShader->Use();
					m_UIShader->SetUniformMat4x4("uProjection", projection);
					if(hoveredElement && element->GetParentIndex() == hoveredElement->GetElementIndex())
						m_UIShader->SetUniformVector4("uColor", glm::vec4(1.0f, 0.0f, 0.0f, 1.0f));
					else
						m_UIShader->SetUniformVector4("uColor", glm::vec4(1.0f));

					element->Render(m_UIShader);
					break;
				}
				case ElementType::Image:
				{
					m_UIShader->Use();
					m_UIShader->SetUniformMat4x4("uProjection", projection);
					if (hoveredElement && element->GetParentIndex() == hoveredElement->GetElementIndex())
						m_UIShader->SetUniformVector4("uColor", glm::vec4(1.0f, 0.0f, 0.0f, 1.0f));
					else
						m_UIShader->SetUniformVector4("uColor", glm::vec4(1.0f));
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
		}
	}

	void UIManager::RemoveElement(Ref<UIElement> element)
	{
		// Remove from UIManager
		for (size_t i = 0; i < m_Elements.size(); i++)
		{
			if (element->GetElementID() == m_Elements[i]->GetElementID())
			{
				m_Elements.erase(m_Elements.begin() + i); // Remove from UIManager
				break;
			}
		}

		// If it is a container, remove child objects from UIManager
		switch (element->GetType())
		{
			case ElementType::Container:
			{
				UIContainer* container = dynamic_cast<UIContainer*>(element.get());

				// Remove all child elements from UIManager

				for (size_t i = 0; i < m_Elements.size(); i++)
				{
					for (size_t j = 0; j < container->GetChildren().size(); j++)
					{
						if (container->GetChildren()[j]->GetElementID() == m_Elements[i]->GetElementID())
						{
							m_Elements.erase(m_Elements.begin() + i); // Remove from UIManager
							i--;
						}
					}
				}

				container->ClearElements();
				break;
			}
			case ElementType::Grid:
			{
				UIGridContainer* container = dynamic_cast<UIGridContainer*>(element.get());

				for (size_t i = 0; i < m_Elements.size(); i++)
				{
					for (size_t j = 0; j < container->GetChildren().size(); j++)
					{
						if (container->GetChildren()[j]->GetElementID() == m_Elements[i]->GetElementID())
						{
							m_Elements.erase(m_Elements.begin() + i); // Remove from UIManager
							i--;
						}
					}
				}

				container->ClearElements();
				break;
			}
			default:
				break;
		}

		// Check if element is in any other containers
		for (auto container : m_Elements)
		{
			switch (container->GetType())
			{
				case ElementType::Container:
				{
					UIContainer* containerPtr = dynamic_cast<UIContainer*>(container.get());
					containerPtr->RemoveElement(element);
					break;
				}
				case ElementType::Grid:
				{
					UIGridContainer* containerPtr = dynamic_cast<UIGridContainer*>(container.get());
					containerPtr->RemoveElement(element);
					break;
				}
				default:
					break;
			}
		}

		// Delete element ptr
		element.reset();
	}

	Ref<UIElement> UIManager::GetElementByIndex(int elementIndex)
	{
		for (auto element : m_Elements)
		{
			if (element->GetElementIndex() == elementIndex)
				return element;
		}

		return nullptr;
	}
}