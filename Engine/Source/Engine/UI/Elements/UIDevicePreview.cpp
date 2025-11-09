#include "UIDevicePreview.h"

#include "Engine/Core/Application.h"
#include "Engine/Core/Window.h"

#include <Engine/Renderer/Framebuffer.h>
#include "Engine/Renderer/Shader.h"
#include "Engine/UI/UIManager.h"
#include "Engine/UI/Elements/UIButton.h"
#include "Engine/UI/Elements/UIDevice.h"
#include "Engine/Data/HttpClient.h"
#include "UILabel.h"
#include <nlohmann/json.hpp>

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
		m_BGElement->SetImage("Resources/Textures/White.png");
		m_BGElement->SetParentIndex(this->m_ElementIndex);
		m_BGElement->SetElementIndex(elementCount);
		m_BGElement->SetColor(glm::vec4(0.7f, 0.7f, 0.7f, 1.0f));
		m_BGElement->SetZIndex(1.0f);
		elementCount++;

		m_TitleElement = CreateRef<UILabel>(glm::vec2(0.0f, 300.0f), glm::vec2(1000));
		m_TitleElement->SetParentIndex(this->m_ElementIndex);
		m_TitleElement->SetElementIndex(elementCount);
		m_TitleElement->SetZIndex(1.9f);
		m_TitleElement->SetColor(glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
		m_TitleElement->SetTextAlignment(TextAlignment::Center);
		elementCount++;

		m_DividerElement = CreateRef<UIImage>(glm::vec2(0.0f, 275.0f), glm::vec2(3000.0f, 50.0f));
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
		m_IsOnLabelElement->SetTextAlignment(TextAlignment::Center);
		elementCount++;

		m_MLReasonLabelElement = CreateRef<UILabel>(glm::vec2(0.0f, 100.0f), glm::vec2(400.0f));
		m_MLReasonLabelElement->SetParentIndex(this->m_ElementIndex);
		m_MLReasonLabelElement->SetElementIndex(elementCount);
		m_MLReasonLabelElement->SetZIndex(1.9f);
		elementCount++;

		AddElement(m_BGElement);
		AddElement(m_TitleElement);
		AddElement(m_DividerElement);
		AddElement(m_IsOnLabelElement);
		AddElement(m_MLReasonLabelElement);

		manager->PushUIElement(m_BGElement);
		manager->PushUIElement(m_TitleElement);
		manager->PushUIElement(m_DividerElement);
		manager->PushUIElement(m_IsOnLabelElement);
		manager->PushUIElement(m_MLReasonLabelElement);

		SetZIndex(2.0f);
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

	void UIDevicePreview::Render()
	{
		if (!m_IsHidden)
		{
			m_BGElement->Render();
			m_DividerElement->Render();
			m_TitleElement->Render();
			m_IsOnLabelElement->Render();
			m_MLReasonLabelElement->Render();
		}
	}

	void UIDevicePreview::SetIsHidden(bool hidden)
	{
		m_IsHidden = hidden;
		m_BGElement->SetIsHidden(hidden);
		m_TitleElement->SetIsHidden(hidden);
		m_DividerElement->SetIsHidden(hidden);
		m_IsOnLabelElement->SetIsHidden(hidden);
		m_MLReasonLabelElement->SetIsHidden(hidden);
	}

	void UIDevicePreview::SetDisableEvents(bool disableEvents)
	{
		m_DisableEvents = disableEvents;
		m_BGElement->SetDisableEvents(disableEvents);
		m_TitleElement->SetDisableEvents(disableEvents);
		m_DividerElement->SetDisableEvents(disableEvents);
		m_IsOnLabelElement->SetDisableEvents(disableEvents);
		m_MLReasonLabelElement->SetDisableEvents(disableEvents);
	}

	void UIDevicePreview::SetZIndex(float zIndex)
	{
		m_ZIndex = zIndex;
		m_BGElement->SetZIndex(zIndex);
		m_TitleElement->SetZIndex(zIndex + 0.5f);
		m_DividerElement->SetZIndex(zIndex + 0.5f);
		m_IsOnLabelElement->SetZIndex(zIndex + 0.5f);
		m_MLReasonLabelElement->SetZIndex(zIndex + 0.5f);
	}

	void UIDevicePreview::SetDevice(UIDevice* device)
	{
		m_Device = device;
		UpdatePreview();
	}

	void UIDevicePreview::SetTitle(std::string title)
	{
		m_TitleElement->SetText(title);
	}

	void UIDevicePreview::SetMLWarn(bool warn)
	{

	}

	void UIDevicePreview::SetIsOn(bool isOn)
	{
		if (isOn)
			m_IsOnLabelElement->SetText("On");
		else
			m_IsOnLabelElement->SetText("Off");
	}

	void UIDevicePreview::SetMLReason(std::string reason)
	{
		m_MLReasonLabelElement->SetText(reason);
	}

	void UIDevicePreview::UpdatePreview()
	{
		SetTitle(m_Device->GetDeviceProperties().Name);
		SetIsOn(m_Device->GetDeviceProperties().IsOn);
	}
}
