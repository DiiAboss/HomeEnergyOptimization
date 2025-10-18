#include "UIDevicePreview.h"

#include <Engine/Renderer/Framebuffer.h>
#include "Engine/Renderer/Shader.h"
#include "UILabel.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "UIImage.h"

namespace HomeEnergy
{
	UIDevicePreview::UIDevicePreview(glm::vec2 position, glm::vec2 size)
	{
		m_Type = ElementType::Preview;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_Size = size;
		m_ElementID = UUID();

		m_TextShader = CreateRef<Shader>("Resources/Shaders/text.vert", "Resources/Shaders/text.frag");

		// Create Child Elements

		// Create Background Image
		Ref<UIImage> image = CreateRef<UIImage>(glm::vec2(0.0f), m_Size);
		image->SetElementIndex(-1);
		image->SetImage("Resources/Textures/BG.png");
		image->SetParentIndex(this->m_ElementIndex);
		m_Children.push_back(image);

		m_TitleElement = CreateRef<UILabel>(glm::vec2(m_LocalPosition.x / 2.0f, m_LocalPosition.y / 1.25f), glm::vec2(1000));
		m_TitleElement->SetParentIndex(this->m_ElementIndex);
		m_Children.push_back(m_TitleElement);
	}

	UIDevicePreview::UIDevicePreview(glm::vec2 position, glm::vec2 size, UUID elementID)
	{
		m_Type = ElementType::Preview;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_Size = size;
		m_ElementID = elementID;

		m_TextShader = CreateRef<Shader>("Resources/Shaders/text.vert", "Resources/Shaders/text.frag");

		// Create Child Elements

		// Create Background Image
		Ref<UIImage> image = CreateRef<UIImage>(glm::vec2(0.0f), m_Size);
		image->SetElementIndex(-1);
		image->SetImage("Resources/Shaders/BG.png");
		image->SetParentIndex(this->m_ElementIndex);
		m_Children.push_back(image);

		m_TitleElement = CreateRef<UILabel>(glm::vec2(m_LocalPosition.x / 2.0f, m_LocalPosition.y / 1.25f), glm::vec2(1000));
		m_TitleElement->SetParentIndex(this->m_ElementIndex);
		m_Children.push_back(m_TitleElement);
	}

	UIDevicePreview::~UIDevicePreview()
	{
		for (auto element : m_Children)
		{
			element.reset();
		}

		m_Children.clear();
	}

	void UIDevicePreview::Update()
	{
		// Position elements
		for (auto element : m_Children)
		{
			glm::vec2 elementPos = element->GetLocalPosition();
			elementPos.x = elementPos.x + m_WorldPosition.x;
			elementPos.y = elementPos.y + m_WorldPosition.y;
			element->SetPosition(elementPos);
		}
	}

	void UIDevicePreview::Render(Ref<Shader> shader)
	{
		glm::mat4 projection = glm::ortho(0.0f, (float)Application::Get().GetFramebuffer()->GetSpecification().Width, 0.0f, (float)Application::Get().GetFramebuffer()->GetSpecification().Height);

		for (auto element : m_Children)
		{
			switch (element->GetType())
			{
				case ElementType::Button:
				{
					shader->Use();
					shader->SetUniformMat4x4("uProjection", projection);
					element->Render(shader);
					break;
				}
				case ElementType::Image:
				{
					shader->Use();
					shader->SetUniformMat4x4("uProjection", projection);
					shader->SetUniformVector4("uColor", glm::vec4(1.0f));
					element->Render(shader);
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

	void UIDevicePreview::SetTitle(std::string title)
	{
		m_TitleElement->SetText(title);
	}
}
