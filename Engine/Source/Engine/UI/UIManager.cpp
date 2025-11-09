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
#include "Engine/Renderer/Texture.h"
#include "Elements/UIDevice.h"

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

	void UIManager::UpdateElements(float deltaTime)
	{
		for (auto element : m_Elements)
		{
			element->Update(deltaTime);
		}
	}

	void UIManager::RenderElements()
	{
		for (auto element : m_Elements)
		{
			if (element->GetParentIndex() == -1 && element->GetType() == ElementType::Graph)
			{
				element->Render();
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

	void UIManager::RemoveElement(UIElement* element)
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
		if (element)
		{
			switch (element->GetType())
			{
			case ElementType::Container:
			{
				UIContainer* container = dynamic_cast<UIContainer*>(element);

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
				UIGridContainer* container = dynamic_cast<UIGridContainer*>(element);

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
				bool found = containerPtr->RemoveElement(element);
				if (found)
					return;
				break;
			}
			default:
				break;
			}
		}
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