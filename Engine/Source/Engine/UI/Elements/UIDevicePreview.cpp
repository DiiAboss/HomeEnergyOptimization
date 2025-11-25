#include "UIDevicePreview.h"

#include "Engine/Core/Application.h"
#include "Engine/Core/Window.h"

#include <Engine/Renderer/Framebuffer.h>
#include "Engine/Renderer/Shader.h"
#include "Engine/UI/UIManager.h"
#include "Engine/UI/Elements/UIButton.h"
#include "Engine/UI/Elements/UIDevice.h"
#include "Engine/UI/Elements/UIImageButton.h"
#include "Engine/UI/Elements/UIGraph.h"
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

		m_DisableEvents = true;

		// Create Background Image
		m_BGElement = CreateRef<UIImage>(glm::vec2(0.0f), m_WorldSize);
		m_BGElement->SetElementIndex(-1);
		m_BGElement->SetImage("Resources/Textures/White.png");
		m_BGElement->SetParentIndex(this->m_ElementIndex);
		m_BGElement->SetElementIndex(elementCount);
		m_BGElement->SetColor(glm::vec4(0.7f, 0.7f, 0.7f, 1.0f));
		m_BGElement->SetZIndex(1.0f);
		m_BGElement->SetDisableEvents(false);
		elementCount++;

		m_TitleElement = CreateRef<UILabel>(glm::vec2(100.0f, 150.0f), glm::vec2(1000));
		m_TitleElement->SetParentIndex(this->m_ElementIndex);
		m_TitleElement->SetElementIndex(elementCount);
		m_TitleElement->SetZIndex(1.9f);
		m_TitleElement->SetColor(glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
		m_TitleElement->SetTextAlignment(TextAlignment::Center);
		elementCount++;

		m_DividerElement = CreateRef<UIImage>(glm::vec2(0.0f, 125.0f), glm::vec2(7000.0f, 50.0f));
		m_DividerElement->SetElementIndex(-1);
		m_DividerElement->SetImage("Resources/Textures/Black.png");
		m_DividerElement->SetParentIndex(this->m_ElementIndex);
		m_DividerElement->SetElementIndex(elementCount);
		m_DividerElement->SetZIndex(1.2f);
		elementCount++;

		m_MiniLineGraph = CreateRef<UIImageButton>(glm::vec2(0.0f, -100.0f), glm::vec2(1000.0f));
		m_MiniLineGraph->InitializeImageButton(manager, elementCount);
		elementCount++;
		m_MiniLineGraph->SetZIndex(0.5f);
		m_MiniLineGraph->SetButtonImage("Resources/Textures/LineGraphIcon.png");
		m_MiniLineGraph->AssignImageFunction([&]()
		{
			m_ShowLineGraph = true;
		});

		m_LargeLineGraph = CreateRef<UIGraph>(glm::vec2(0.0f, 0.0f), glm::vec2(250.0f, 250.0f));
		GraphData data;
		data.Type = GraphType::Line;
		data.Range.MaxY = 10000;
		data.Range.MaxX = 5;
		data.LineData.Points.push_back({ 1.0f, 1000.0f });
		data.LineData.Points.push_back({ 2.0f, 3000.0f });
		data.LineData.Points.push_back({ 3.0f, 2000.0f });
		data.LineData.Points.push_back({ 4.0f, 6000.0f });
		data.LineData.Points.push_back({ 5.0f, 9000.0f });

		data.LineData.YAxis.push_back("0");
		data.LineData.YAxis.push_back("2000");
		data.LineData.YAxis.push_back("4000");
		data.LineData.YAxis.push_back("6000");
		data.LineData.YAxis.push_back("8000");
		data.LineData.YAxis.push_back("10000");

		data.LineData.XAxis.push_back("1");
		data.LineData.XAxis.push_back("2");
		data.LineData.XAxis.push_back("3");
		data.LineData.XAxis.push_back("4");
		data.LineData.XAxis.push_back("5");

		data.Title = "Power-Over-Time Graph";
		data.XAxisLabel = "Hour";
		data.YAxisLabel = "Power Usage";

		m_LargeLineGraph->InitializeGraph(manager, elementCount, data);
		m_LargeLineGraph->SetZIndex(1.0f);

		AddElement(m_BGElement);
		AddElement(m_TitleElement);
		AddElement(m_DividerElement);
		AddElement(m_MiniLineGraph);
		AddElement(m_LargeLineGraph);

		manager->PushUIElement(m_BGElement);
		manager->PushUIElement(m_TitleElement);
		manager->PushUIElement(m_DividerElement);
		manager->PushUIElement(m_MiniLineGraph);
		manager->PushUIElement(m_LargeLineGraph);

		SetZIndex(2.0f);
	}

	void UIDevicePreview::Update(float deltaTime)
	{
		UIContainer::Update(deltaTime);

		// Position elements
		for (auto element : m_Children)
		{
			if (element->GetType() != ElementType::Graph)
			{
				glm::vec2 elementPos = element->GetLocalPosition();
				elementPos.x = elementPos.x + m_WorldPosition.x;
				elementPos.y = elementPos.y + m_WorldPosition.y;
				element->SetPosition(elementPos);
			}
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
			m_MiniLineGraph->Render();

			if (m_ShowLineGraph)
				m_LargeLineGraph->Render();
		}
	}

	void UIDevicePreview::SetIsHidden(bool hidden)
	{
		m_IsHidden = hidden;
		m_BGElement->SetIsHidden(hidden);
		m_TitleElement->SetIsHidden(hidden);
		m_DividerElement->SetIsHidden(hidden);
		m_MiniLineGraph->SetIsHidden(hidden);
		m_LargeLineGraph->SetIsHidden(hidden);

		if (hidden)
			m_ShowLineGraph = false; // Close graph when done
	}

	void UIDevicePreview::SetDisableEvents(bool disableEvents)
	{
		m_DisableEvents = disableEvents;
		m_BGElement->SetDisableEvents(disableEvents);
		m_TitleElement->SetDisableEvents(disableEvents);
		m_DividerElement->SetDisableEvents(disableEvents);
		m_MiniLineGraph->SetDisableEvents(disableEvents);
		m_LargeLineGraph->SetDisableEvents(disableEvents);
	}

	void UIDevicePreview::SetZIndex(float zIndex)
	{
		m_ZIndex = zIndex;
		m_BGElement->SetZIndex(zIndex);
		m_TitleElement->SetZIndex(zIndex + 0.5f);
		m_DividerElement->SetZIndex(zIndex + 0.5f);
		m_MiniLineGraph->SetZIndex(zIndex + 0.5f);
		m_LargeLineGraph->SetZIndex(zIndex + 0.8f);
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

	}

	void UIDevicePreview::SetMLReason(std::string reason)
	{

	}

	void UIDevicePreview::UpdatePreview()
	{
		SetTitle(m_Device->GetDeviceProperties().Name);
		SetIsOn(m_Device->GetDeviceProperties().IsOn);
	}
}
