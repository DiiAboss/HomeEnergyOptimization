#include "UIDevice.h"
#include "Engine/UI/UIManager.h"
#include "Engine/UI/Elements/UILabel.h"
#include "Engine/UI/Elements/UIImage.h"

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

	void UIDevice::Render(Ref<Shader> shader)
	{
	}

	void UIDevice::InitialzeDevice(DeviceProperties properties, Ref<UIManager> manager, int& elementCount)
	{
		m_DeviceProperties = properties;

		SetElementIndex(elementCount);
		elementCount++;
		m_DeviceImage = CreateRef<UIImage>(glm::vec2(0.0f), glm::vec2(950.0f));
		m_DeviceImage->SetElementIndex(elementCount);
		m_DeviceImage->SetHoveredColor(glm::vec4(1.0f, 0.0f, 0.0f, 1.0f));
		m_DeviceImage->SetPressedColor(glm::vec4(0.5f, 0.0f, 0.0f, 1.0f));
		elementCount++;
		m_DeviceTitle = CreateRef<UILabel>(glm::vec2(0.0f, -75.0f), glm::vec2(950.0f));
		m_DeviceTitle->SetText(m_DeviceProperties.Name);
		m_DeviceTitle->SetElementIndex(elementCount);
		elementCount++;

		switch (m_DeviceProperties.Type)
		{
			case HomeEnergy::DeviceType::Light:
			{
				m_DeviceImage->SetImage("Resources/Textures/LightOnIcon.png");
				break;
			}
			case HomeEnergy::DeviceType::Camera:
			{
				m_DeviceImage->SetImage("Resources/Textures/CameraIcon.png");
				break;
			}
			case HomeEnergy::DeviceType::Door:
			{
				m_DeviceImage->SetImage("Resources/Textures/DoorIcon.png");
				break;
			}
			default:
				break;
		}

		AddElement(m_DeviceImage);
		AddElement(m_DeviceTitle);

		manager->PushUIElement(m_DeviceImage);
		manager->PushUIElement(m_DeviceTitle);
	}
}