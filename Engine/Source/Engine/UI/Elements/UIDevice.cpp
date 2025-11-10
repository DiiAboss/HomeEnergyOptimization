#include "UIDevice.h"
#include "Engine/UI/UIManager.h"
#include "Engine/UI/Elements/UILabel.h"
#include "Engine/UI/Elements/UIImage.h"
#include "Engine/UI/Elements/UIButton.h"
#include "Engine/UI/Elements/UIToggle.h"
#include "Engine/Renderer/Texture.h"

namespace HomeEnergy
{
	UIDevice::UIDevice(glm::vec2 position, glm::vec2 size)
	{
		m_Type = ElementType::Device;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_LocalSize = size;
		m_WorldSize = size;
		m_ElementID = UUID();
	}

	UIDevice::UIDevice(glm::vec2 position, glm::vec2 size, UUID elementID)
	{
		m_Type = ElementType::Device;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_LocalSize = size;
		m_WorldSize = size;
		m_ElementID = elementID;
	}

	UIDevice::~UIDevice()
	{
		for (auto element : m_Children)
		{
			element.reset();
		}

		m_Children.clear();
	}

	void UIDevice::Update(float deltaTime)
	{
		UIContainer::Update(deltaTime);

		if (m_DeviceProperties.IsOn)
		{
			m_DeviceToggle->SetState(true);
			m_DeviceStatus->SetText("Status: Active");
		}
		else
		{
			m_DeviceToggle->SetState(false);
			m_DeviceStatus->SetText("Status: Off");
		}

		std::ostringstream powerStr;
		powerStr << std::fixed << std::setprecision(2) << m_DeviceProperties.Usage << "W";

		std::string powerFinal = "Power: " + powerStr.str();
		m_DevicePower->SetText(powerFinal);
	}

	void UIDevice::Render()
	{
		m_DeviceBG->Render();
		m_DeviceTitle->Render();
		m_DeviceStatus->Render();
		m_DevicePower->Render();
		//m_DeviceMode->Render();
		//m_DeviceSwitchMode->Render();
		m_DeviceToggle->Render();
	}

	void UIDevice::InitialzeDevice(DeviceProperties properties, Ref<UIManager> manager, int& elementCount)
	{
		m_DeviceProperties = properties;

		SetElementIndex(elementCount);
		elementCount++;

		m_DeviceBG = CreateRef<UIImage>(glm::vec2(100.0f, 0.0f), glm::vec2(4800, 800));
		m_DeviceBG->SetImage("Resources/Textures/White.png");
		m_DeviceBG->SetElementIndex(elementCount);
		m_DeviceBG->SetZIndex(0.2f);
		elementCount++;

		m_DeviceTitle = CreateRef<UILabel>(glm::vec2(-100.0f, 15.0f), glm::vec2(300.0f));
		m_DeviceTitle->SetText(m_DeviceProperties.Name);
		m_DeviceTitle->SetElementIndex(elementCount);
		m_DeviceTitle->SetColor(glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
		m_DeviceTitle->SetZIndex(0.5f);
		m_DeviceTitle->SetIsBold(true);
		elementCount++;

		m_DeviceStatus = CreateRef<UILabel>(glm::vec2(-100.0f, -10.0f), glm::vec2(250.0f));
		m_DeviceStatus->SetElementIndex(elementCount);
		m_DeviceStatus->SetColor(glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
		m_DeviceStatus->SetZIndex(0.5f);
		elementCount++;

		m_DevicePower = CreateRef<UILabel>(glm::vec2(-100.0f, -30.0f), glm::vec2(250.0f));
		m_DevicePower->SetText("Power: " + std::to_string(m_DeviceProperties.Usage));
		m_DevicePower->SetElementIndex(elementCount);
		m_DevicePower->SetColor(glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
		m_DevicePower->SetZIndex(0.5f);
		elementCount++;

		m_DeviceToggle = CreateRef<UIToggle>(glm::vec2(250.0f, 0.0f), glm::vec2(500.0f));
		m_DeviceToggle->Initialize(manager, elementCount);
		m_DeviceToggle->SetState(m_DeviceProperties.IsOn);
		m_DeviceToggle->SetZIndex(0.5f);
		m_DeviceToggle->SetOnToggle([&](bool toggle)
		{
			m_DeviceToggle->SetState(toggle);
			m_DeviceProperties.IsOn = toggle;
		});
		elementCount++;

		AddElement(m_DeviceBG);
		AddElement(m_DeviceTitle);
		AddElement(m_DeviceStatus);
		AddElement(m_DevicePower);
		AddElement(m_DeviceToggle);

		manager->PushUIElement(m_DeviceBG);
		manager->PushUIElement(m_DeviceTitle);
		manager->PushUIElement(m_DeviceStatus);
		manager->PushUIElement(m_DevicePower);
		manager->PushUIElement(m_DeviceToggle);
	}
}