#include "UIButton.h"
#include "Engine/UI/UIManager.h"
#include "UIImage.h"
#include "UILabel.h"

namespace HomeEnergy
{
	UIButton::UIButton(glm::vec2 position, glm::vec2 size)
	{
		m_Type = ElementType::Button;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_LocalSize = size;
		m_WorldSize = size;
		m_ElementID = UUID();
	}

	UIButton::UIButton(glm::vec2 position, glm::vec2 size, UUID elementID)
	{
		m_Type = ElementType::Button;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_LocalSize = size;
		m_WorldSize = size;
		m_ElementID = elementID;
	}

	void UIButton::Update(float deltaTime)
	{
		UIElement::Update(deltaTime);

		// Position elements
		{
			glm::vec2 elementPos = m_Visual->GetLocalPosition();
			elementPos.x = elementPos.x + m_WorldPosition.x;
			elementPos.y = elementPos.y + m_WorldPosition.y;
			m_Visual->SetPosition(elementPos);
		}

		{
			glm::vec2 elementPos = m_Label->GetLocalPosition();
			elementPos.x = elementPos.x + m_WorldPosition.x;
			elementPos.y = elementPos.y + m_WorldPosition.y;
			m_Label->SetPosition(elementPos);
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

		//// Scale elements
		//{
		//	glm::vec2 elementScale = m_Visual->GetLocalSize();
		//	elementScale.x = m_WorldSize.x;
		//	elementScale.y = m_WorldSize.y;
		//	m_Visual->SetSize(elementScale);
		//}

		//{
		//	glm::vec2 elementScale = m_Label->GetLocalSize();
		//	elementScale.x = m_WorldSize.x * 0.5f;
		//	elementScale.y = m_WorldSize.y * 0.5f;
		//	m_Label->SetSize(elementScale);
		//}
	}

	void UIButton::Render()
	{
		m_Visual->Render();
		m_Label->Render();
	}

	void UIButton::InitializeButton(Ref<UIManager> manager, int& elementCount, std::string buttonLabel, glm::vec2 buttonSize)
	{
		SetElementIndex(elementCount);
		elementCount++;

		m_Visual = CreateRef<UIImage>(glm::vec2(-10.0f, 5.0f), glm::vec2(buttonSize.x, buttonSize.y));
		m_Visual->SetImage("Resources/Textures/White.png");
		m_Visual->SetElementIndex(elementCount);
		elementCount++;

		m_Label = CreateRef<UILabel>(glm::vec2(0.0f, 0.0f), m_WorldSize);
		m_Label->SetText(buttonLabel);
		m_Label->SetElementIndex(elementCount);
		m_Label->SetZIndex(0.5f);
		m_Label->SetColor(glm::vec3(0.0f));
		m_Label->SetIsBold(true);
		m_Label->SetTextAlignment(TextAlignment::Center);
		elementCount++;

		m_Visual->SetParentIndex(this->m_ElementIndex);
		m_Label->SetParentIndex(this->m_ElementIndex);

		manager->PushUIElement(m_Label);
		manager->PushUIElement(m_Visual);
	}

	void UIButton::AssignFunction(std::function<void()> func)
	{
		m_Callback = func;
	}

	void UIButton::OnPressed()
	{
		m_Callback();
	}
	
	void UIButton::SetIsHovered(bool hovered)
	{
		m_IsHovered = hovered;
		m_Label->SetIsHovered(hovered);
		m_Visual->SetIsHovered(hovered);
	}

	void UIButton::SetIsPressed(bool pressed)
	{
		m_IsPressed = pressed;
		m_Label->SetIsPressed(pressed);
		m_Visual->SetIsPressed(pressed);
	}

	void UIButton::SetIsHidden(bool hidden)
	{
		m_IsHidden = hidden;
		m_Label->SetIsHidden(hidden);
		m_Visual->SetIsHidden(hidden);
	}

	void UIButton::SetDisableEvents(bool disableEvents)
	{
		m_DisableEvents = disableEvents;
		m_Label->SetDisableEvents(disableEvents);
		m_Visual->SetDisableEvents(disableEvents);
	}

	void UIButton::SetZIndex(float zIndex)
	{
		m_Label->SetZIndex(zIndex + 0.5f);
		m_Visual->SetZIndex(zIndex);
	}

	void UIButton::SetColor(glm::vec4 color)
	{
		m_OriginalColor = color;
		m_Visual->SetColor(color);
	}

	void UIButton::SetTextColor(glm::vec3 color)
	{
		m_Label->SetColor(color);
	}
}