#include "UIImageButton.h"
#include "Engine/UI/UIManager.h"
#include "UIImage.h"
#include "UILabel.h"

namespace HomeEnergy
{
	UIImageButton::UIImageButton(glm::vec2 position, glm::vec2 size)
	{
		m_Type = ElementType::ImageButton;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_LocalSize = size;
		m_WorldSize = size;
		m_ElementID = UUID();
	}

	UIImageButton::UIImageButton(glm::vec2 position, glm::vec2 size, UUID elementID)
	{
		m_Type = ElementType::ImageButton;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_LocalSize = size;
		m_WorldSize = size;
		m_ElementID = elementID;
	}

	void UIImageButton::Update(float deltaTime)
	{
		UIElement::Update(deltaTime);

		// Position elements
		{
			glm::vec2 elementPos = m_Visual->GetLocalPosition();
			elementPos.x = elementPos.x + m_WorldPosition.x;
			elementPos.y = elementPos.y + m_WorldPosition.y;
			m_Visual->SetPosition(elementPos);
		}

		if (m_IsHovered && !m_IsPressed)
		{
			m_Visual->SetColor(m_OriginalColor * glm::vec4(0.8f, 0.8f, 0.8f, 1.0f));
		}
		else if (m_IsPressed)
		{
			m_Visual->SetColor(m_OriginalColor * glm::vec4(0.5f, 0.5f, 0.5f, 1.0f));
		}
		else
		{
			m_Visual->SetColor(m_OriginalColor);
		}
	}

	void UIImageButton::Render()
	{
		m_Visual->Render();
	}

	void UIImageButton::InitializeImageButton(Ref<UIManager> manager, int& elementCount)
	{
		SetElementIndex(elementCount);
		elementCount++;

		m_Visual = CreateRef<UIImage>(glm::vec2(0.0f), glm::vec2(m_WorldSize.x, m_WorldSize.y));
		m_Visual->SetImage("Resources/Textures/White.png");
		m_Visual->SetElementIndex(elementCount);
		elementCount++;

		m_Visual->SetParentIndex(this->m_ElementIndex);

		manager->PushUIElement(m_Visual);
	}

	void UIImageButton::AssignImageFunction(std::function<void()> func)
	{
		m_Callback = func;
	}

	void UIImageButton::OnImagePressed()
	{
		m_Callback();
	}

	void UIImageButton::SetIsHovered(bool hovered)
	{
		m_IsHovered = hovered;
		m_Visual->SetIsHovered(hovered);
	}

	void UIImageButton::SetIsPressed(bool pressed)
	{
		m_IsPressed = pressed;
		m_Visual->SetIsPressed(pressed);
	}

	void UIImageButton::SetIsHidden(bool hidden)
	{
		m_IsHidden = hidden;
		m_Visual->SetIsHidden(hidden);
	}

	void UIImageButton::SetDisableEvents(bool disableEvents)
	{
		m_DisableEvents = disableEvents;
		m_Visual->SetDisableEvents(disableEvents);
	}

	void UIImageButton::SetZIndex(float zIndex)
	{
		m_Visual->SetZIndex(zIndex);
	}

	void UIImageButton::SetImageColor(glm::vec4 color)
	{
		m_OriginalColor = color;
		m_Visual->SetColor(color);
	}

	void UIImageButton::SetButtonImage(std::filesystem::path path)
	{
		m_Visual->SetImage(path);
	}

	void UIImageButton::SetButtonImage(Ref<Texture> image)
	{
		m_Visual->SetImage(image);
	}
}