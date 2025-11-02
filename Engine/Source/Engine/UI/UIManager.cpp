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

		m_LightOnIcon = CreateRef<Texture>("Resources/Textures/LightOnIcon.png");
		m_LightOffIcon = CreateRef<Texture>("Resources/Textures/LightOffIcon.png");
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
		glm::mat4 projection = glm::ortho(0.0f, (float)Application::Get().GetFramebuffer()->GetSpecification().Width, 0.0f, (float)Application::Get().GetFramebuffer()->GetSpecification().Height, -2.0f, 2.0f);

		for (auto element : m_Elements)
		{
			if (element && !element->IsHidden())
			{
				switch (element->GetType())
				{
					case ElementType::Image:
					{
						UIImage* uiImage = dynamic_cast<UIImage*>(element.get());

						m_UIShader->Use();
						m_UIShader->SetUniformMat4x4("uProjection", projection);

						glm::vec4 defaultColor = glm::vec4(1.0f);

						if (uiImage->GetParentIndex() != -1)
						{
							Ref<UIElement> parentElement = GetElementByIndex(uiImage->GetParentIndex());
							if (parentElement->GetType() == ElementType::Device)
							{
								UIDevice* uiDevice = dynamic_cast<UIDevice*>(parentElement.get());

								switch (uiDevice->GetDeviceProperties().Type)
								{
									case DeviceType::Light:
									{
										if (uiDevice->GetDeviceProperties().IsOn)
											uiDevice->GetDeviceImage()->SetImage(m_LightOnIcon);
										else
											uiDevice->GetDeviceImage()->SetImage(m_LightOffIcon);
										break;
									}
									default:
										break;
								}

								if (uiDevice->GetDeviceProperties().MLWarn)
								{
									uiDevice->GetWarnImage()->SetIsHidden(false);
								}
								else
								{
									uiDevice->GetWarnImage()->SetIsHidden(true);
								}

								if (uiDevice->GetDeviceProperties().IsOn)
									defaultColor = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
								else
									defaultColor = glm::vec4(0.5f, 0.5f, 0.5f, 1.0f);
							}
						}

						if (element->IsPressed() && !element->GetDisableEvents())
							m_UIShader->SetUniformVector4("uColor", glm::vec4(0.3f, 0.3f, 0.3f, 1.0f));
						else if (element->IsHovered() && !element->GetDisableEvents())
							m_UIShader->SetUniformVector4("uColor", glm::vec4(0.4f, 0.4f, 0.4f, 1.0f));
						else
							m_UIShader->SetUniformVector4("uColor", defaultColor);

						element->Render(m_UIShader);
						break;
					}
					default:
						break;
				}
			}
		}

		// Render Text after everything so it is drawn on top
		for (auto element : m_Elements)
		{
			if (element && !element->IsHidden())
			{
				switch (element->GetType())
				{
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