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

	}

	void UIDevice::Render()
	{
		m_DeviceBG->Render();
		m_DeviceTitle->Render();
		m_DeviceStatus->Render();
		m_DevicePower->Render();
		//m_DeviceMode->Render();
		//m_DeviceSwitchMode->Render();
		//m_DeviceToggle->Render();
	}

	void UIDevice::InitialzeDevice(DeviceProperties properties, Ref<UIManager> manager, int& elementCount)
	{
		m_DeviceProperties = properties;

		SetElementIndex(elementCount);
		elementCount++;

		m_DeviceBG = CreateRef<UIImage>(glm::vec2(0.0f), glm::vec2(3200, 1600));
		m_DeviceBG->SetImage("Resources/Textures/White.png");
		m_DeviceBG->SetElementIndex(elementCount);
		elementCount++;

		m_DeviceTitle = CreateRef<UILabel>(glm::vec2(0.0f, 25.0f), glm::vec2(750.0f));
		m_DeviceTitle->SetText(m_DeviceProperties.Name);
		m_DeviceTitle->SetElementIndex(elementCount);
		elementCount++;

		m_DeviceStatus = CreateRef<UILabel>(glm::vec2(0.0f, 0.0f), glm::vec2(250.0f));
		if(m_DeviceProperties.IsOn)
			m_DeviceStatus->SetText("Status: Active");
		else
			m_DeviceStatus->SetText("Status: Off");
		m_DeviceStatus->SetElementIndex(elementCount);
		elementCount++;

		m_DevicePower = CreateRef<UILabel>(glm::vec2(0.0f, -25.0f), glm::vec2(250.0f));
		m_DevicePower->SetText("Power: " + std::to_string(m_DeviceProperties.Power));
		m_DevicePower->SetElementIndex(elementCount);
		elementCount++;

		AddElement(m_DeviceTitle);
		AddElement(m_DeviceStatus);
		AddElement(m_DevicePower);

		manager->PushUIElement(m_DeviceTitle);
		manager->PushUIElement(m_DeviceStatus);
		manager->PushUIElement(m_DevicePower);
	}
}