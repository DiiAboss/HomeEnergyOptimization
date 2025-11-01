#include "UIDevicePreview.h"

#include <Engine/Renderer/Framebuffer.h>
#include "Engine/Renderer/Shader.h"
#include "Engine/UI/UIManager.h"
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
		m_LocalSize = size;
		m_WorldSize = size;
		m_ElementID = UUID();
	}

	UIDevicePreview::UIDevicePreview(glm::vec2 position, glm::vec2 size, UUID elementID)
	{
		m_Type = ElementType::Preview;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_LocalSize = size;
		m_WorldSize = size;
		m_ElementID = elementID;
	}

	UIDevicePreview::~UIDevicePreview()
	{
		for (auto element : m_Children)
		{
			element.reset();
		}

		m_Children.clear();
	}

	void UIDevicePreview::InitializePreview(Ref<UIManager> manager, int& elementCount)
	{
		SetElementIndex(elementCount);
		elementCount++;

		// Create Background Image
		m_BGElement = CreateRef<UIImage>(glm::vec2(0.0f), m_WorldSize);
		m_BGElement->SetElementIndex(-1);
		m_BGElement->SetImage("Resources/Textures/BG.png");
		m_BGElement->SetParentIndex(this->m_ElementIndex);
		m_BGElement->SetElementIndex(elementCount);
		m_BGElement->SetZIndex(1.0f);
		elementCount++;

		m_TitleElement = CreateRef<UILabel>(glm::vec2(0.0f, 300.0f), glm::vec2(1000));
		m_TitleElement->SetParentIndex(this->m_ElementIndex);
		m_TitleElement->SetElementIndex(elementCount);
		m_TitleElement->SetZIndex(1.9f);
		elementCount++;

		m_DividerElement = CreateRef<UIImage>(glm::vec2(0.0f, 275.0f), glm::vec2(2000.0f, 50.0f));
		m_DividerElement->SetElementIndex(-1);
		m_DividerElement->SetImage("Resources/Textures/Black.png");
		m_DividerElement->SetParentIndex(this->m_ElementIndex);
		m_DividerElement->SetElementIndex(elementCount);
		m_DividerElement->SetZIndex(1.2f);
		elementCount++;

		m_IsOnLabelElement = CreateRef<UILabel>(glm::vec2(0.0f, 200.0f), glm::vec2(1000));
		m_IsOnLabelElement->SetParentIndex(this->m_ElementIndex);
		m_IsOnLabelElement->SetElementIndex(elementCount);
		m_IsOnLabelElement->SetZIndex(1.9f);
		elementCount++;

		AddElement(m_BGElement);
		AddElement(m_TitleElement);
		AddElement(m_DividerElement);
		AddElement(m_IsOnLabelElement);

		manager->PushUIElement(m_BGElement);
		manager->PushUIElement(m_TitleElement);
		manager->PushUIElement(m_DividerElement);
		manager->PushUIElement(m_IsOnLabelElement);
	}

	void UIDevicePreview::Update(float deltaTime)
	{
		UIContainer::Update(deltaTime);

		// Position elements
		for (auto element : m_Children)
		{
			glm::vec2 elementPos = element->GetLocalPosition();
			elementPos.x = elementPos.x + m_WorldPosition.x;
			elementPos.y = elementPos.y + m_WorldPosition.y;
			element->SetPosition(elementPos);
		}

		//// Scale elements
		//for (auto element : m_Children)
		//{
		//	glm::vec2 elementScale = element->GetLocalSize();
		//	elementScale.x = m_WorldSize.x;
		//	elementScale.y = m_WorldSize.y;
		//	element->SetSize(elementScale);
		//}
	}

	void UIDevicePreview::Render(Ref<Shader> shader)
	{

	}

	void UIDevicePreview::SetIsHidden(bool hidden)
	{
		m_IsHidden = hidden;
		m_BGElement->SetIsHidden(hidden);
		m_TitleElement->SetIsHidden(hidden);
		m_DividerElement->SetIsHidden(hidden);
		m_IsOnLabelElement->SetIsHidden(hidden);
	}

	void UIDevicePreview::SetDisableEvents(bool disableEvents)
	{
		m_DisableEvents = disableEvents;
		m_BGElement->SetDisableEvents(disableEvents);
		m_TitleElement->SetDisableEvents(disableEvents);
		m_DividerElement->SetDisableEvents(disableEvents);
		m_IsOnLabelElement->SetDisableEvents(disableEvents);
	}

	void UIDevicePreview::SetTitle(std::string title)
	{
		m_TitleElement->SetText(title);
	}

	void UIDevicePreview::SetIsOn(bool isOn)
	{
		if (isOn)
			m_IsOnLabelElement->SetText("On");
		else
			m_IsOnLabelElement->SetText("Off");
	}
}
