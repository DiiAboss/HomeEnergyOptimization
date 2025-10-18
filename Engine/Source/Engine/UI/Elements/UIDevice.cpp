#include "UIDevice.h"
#include "Engine/UI/UIManager.h"
#include "Engine/UI/Elements/UILabel.h"

namespace HomeEnergy
{
	UIDevice::UIDevice(glm::vec2 position, glm::vec2 size, DeviceProerties properties, Ref<UIManager> manager, int elementCount)
	{
		m_Type = ElementType::Device;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_Size = size;
		m_ElementID = UUID();

		SetElementIndex(elementCount);

		m_DeviceImage = CreateRef<UIImage>(glm::vec2(0.0f), glm::vec2(950.0f));
		m_DeviceTitle = CreateRef<UILabel>(glm::vec2(0.0f, -75.0f), glm::vec2(950.0f));
		m_DeviceTitle->SetText(m_DeviceName);

		switch (m_DeviceType)
		{
			case HomeEnergy::DeviceType::Light:
			{
				image->SetImage("Resources/Textures/LightOnIcon.png");
				break;
			}
			case HomeEnergy::DeviceType::Camera:
			{
				image->SetImage("Resources/Textures/CameraIcon.png");
				break;
			}
			case HomeEnergy::DeviceType::Door:
			{
				image->SetImage("Resources/Textures/DoorIcon.png");
				break;
			}
			default:
				break;
		}

		container->AddElement(image);
		container->AddElement(label);
	}

	UIDevice::UIDevice(glm::vec2 position, glm::vec2 size, UUID elementID, DeviceProerties properties, Ref<UIManager> manager, int elementCount)
	{
		m_Type = ElementType::Device;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_Size = size;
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

	void UIDevice::Update()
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

	void UIDevice::Render(Ref<Shader> shader)
	{
	}

	void UIDevice::InitialzeElements()
	{
		
	}
}