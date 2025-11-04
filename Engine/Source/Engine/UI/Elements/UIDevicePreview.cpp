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

		m_MLReasonLabelElement = CreateRef<UILabel>(glm::vec2(0.0f, 100.0f), glm::vec2(400.0f));
		m_MLReasonLabelElement->SetParentIndex(this->m_ElementIndex);
		m_MLReasonLabelElement->SetElementIndex(elementCount);
		m_MLReasonLabelElement->SetZIndex(1.9f);
		elementCount++;

		//m_OnOffButtonElement = CreateRef<UIButton>(glm::vec2(0.0f, -250.0f), glm::vec2(1000, 1000));
		//m_OnOffButtonElement->InitializeButton(manager, elementCount, "Power");
		//m_OnOffButtonElement->SetParentIndex(this->m_ElementIndex);
		//m_OnOffButtonElement->SetZIndex(1.5f);
		//m_OnOffButtonElement->AssignFunction([&]()
		//{
		//	m_Device->GetDeviceProperties().IsOn = !m_Device->GetDeviceProperties().IsOn;
		//	m_Device->GetDeviceProperties().MLWarn = false;
		//	m_Device->GetDeviceProperties().MLReason = "ML recommends maintaining current state";
		//
		//	nlohmann::json j;
		//	j["device_id"] = m_Device->GetDeviceProperties().Name;
		//	j["action"] = (int)m_Device->GetDeviceProperties().IsOn;
		//
		//	Debug::Log(LogType::Warning, j.dump(4));
		//
		//	HttpClient::SendTON8N(j.dump(4));
		//	UpdatePreview();
		//});

		AddElement(m_BGElement);
		AddElement(m_TitleElement);
		AddElement(m_DividerElement);
		AddElement(m_IsOnLabelElement);
		AddElement(m_MLReasonLabelElement);
		AddElement(m_OnOffButtonElement);

		manager->PushUIElement(m_BGElement);
		manager->PushUIElement(m_TitleElement);
		manager->PushUIElement(m_DividerElement);
		manager->PushUIElement(m_IsOnLabelElement);
		manager->PushUIElement(m_MLReasonLabelElement);
		manager->PushUIElement(m_OnOffButtonElement);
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
			m_TitleElement->Render();
			m_DividerElement->Render();
			m_IsOnLabelElement->Render();
			m_MLReasonLabelElement->Render();
			m_OnOffButtonElement->Render();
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
		m_OnOffButtonElement->SetIsHidden(hidden);
	}

	void UIDevicePreview::SetDisableEvents(bool disableEvents)
	{
		m_DisableEvents = disableEvents;
		m_BGElement->SetDisableEvents(disableEvents);
		m_TitleElement->SetDisableEvents(disableEvents);
		m_DividerElement->SetDisableEvents(disableEvents);
		m_IsOnLabelElement->SetDisableEvents(disableEvents);
		m_MLReasonLabelElement->SetDisableEvents(disableEvents);
		m_OnOffButtonElement->SetDisableEvents(disableEvents);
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
		for (auto& childElement : m_Device->GetChildren())
		{
			if (childElement->GetType() == ElementType::Text)
			{
				UILabel* label = dynamic_cast<UILabel*>(childElement.get());
				SetTitle(label->GetText());
			}
		}

		SetIsOn(m_Device->GetDeviceProperties().IsOn);
		SetMLReason(m_Device->GetDeviceProperties().MLReason);
	}
}
