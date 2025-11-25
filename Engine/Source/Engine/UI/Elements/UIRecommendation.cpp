#include "UIRecommendation.h"
#include "Engine/UI/UIManager.h"
#include "Engine/UI/Elements/UILabel.h"
#include "Engine/UI/Elements/UIImage.h"
#include "Engine/UI/Elements/UIBlock.h"
#include "Engine/UI/Elements/UIButton.h"
#include "../../../../../Runtime/Source/Runtime/RuntimeLayer.h"

namespace HomeEnergy
{
	UIRecommendation::UIRecommendation(glm::vec2 position, glm::vec2 size)
	{
		m_Type = ElementType::Recommendation;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_LocalSize = size;
		m_WorldSize = size;
		m_ElementID = UUID();
	}

	UIRecommendation::UIRecommendation(glm::vec2 position, glm::vec2 size, UUID elementID)
	{
		m_Type = ElementType::Recommendation;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_LocalSize = size;
		m_WorldSize = size;
		m_ElementID = elementID;
	}

	UIRecommendation::~UIRecommendation()
	{
		for (auto element : m_Children)
		{
			element.reset();
		}

		m_Children.clear();
	}

	void UIRecommendation::Update(float deltaTime)
	{
		UIContainer::Update(deltaTime);
	}

	void UIRecommendation::Render()
	{
		if (!m_IsDisabled)
		{
			m_BG->Render();
			m_DeviceTitle->Render();
			m_PreBlock->Render();
			m_PostBlock->Render();
			m_MLReason->Render();
			m_ApplyButton->Render();
			m_IgnoreButton->Render();
		}
	}

	void UIRecommendation::Initialize(Ref<UIManager> manager, int& elementCount, RuntimeLayer* runtime, RecomendationInformation info)
	{
		m_Runtime = runtime;

		m_Info = info;

		SetElementIndex(elementCount);
		elementCount++;

		m_BG = CreateRef<UIImage>(glm::vec2(0.0f, -20.0f), glm::vec2(1800, 1400));
		m_BG->SetImage("Resources/Textures/White.png");
		m_BG->SetElementIndex(elementCount);
		elementCount++;

		m_DeviceTitle = CreateRef<UILabel>(glm::vec2(0.0f, 30.0f), glm::vec2(300.0f));
		m_DeviceTitle->SetText(info.DeviceTitle);
		m_DeviceTitle->SetElementIndex(elementCount);
		m_DeviceTitle->SetColor(glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
		m_DeviceTitle->SetZIndex(0.5f);
		m_DeviceTitle->SetTextAlignment(TextAlignment::Center);
		m_DeviceTitle->SetIsBold(true);
		m_DeviceTitle->SetDisableEvents(true);
		elementCount++;

		m_PreBlock = CreateRef<UIBlock>(glm::vec2(-50.0f, -10.0f), glm::vec2(600.0f, 400.0f));
		m_PreBlock->InitialzeBlock(manager, elementCount, "");
		m_PreBlock->SetDisableEvents(true);
		m_PreBlock->SetBlockText("On");
		m_PreBlock->SetBlockColor(glm::vec4(0.0f, 1.0f, 0.0f, 1.0f));
		m_PreBlock->SetBlockTextColor(glm::vec4(0.0f, 0.5f, 0.0f, 1.0f));
		m_PreBlock->SetZIndex(0.25f);
		elementCount++;

		m_PostBlock = CreateRef<UIBlock>(glm::vec2(50.0f, -10.0f), glm::vec2(600.0f, 400.0f));
		m_PostBlock->InitialzeBlock(manager, elementCount, "");
		m_PostBlock->SetDisableEvents(true);
		m_PostBlock->SetBlockText("Off");
		m_PostBlock->SetBlockColor(glm::vec4(1.0f, 0.0f, 0.0f, 1.0f));
		m_PostBlock->SetBlockTextColor(glm::vec4(0.3f, 0.0f, 0.0f, 1.0f));
		m_PostBlock->SetZIndex(0.25f);
		elementCount++;

		m_MLReason = CreateRef<UILabel>(glm::vec2(0.0f, -45.0f), glm::vec2(250.0f));
		m_MLReason->SetText(info.MLReason);
		m_MLReason->SetElementIndex(elementCount);
		m_MLReason->SetColor(glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
		m_MLReason->SetZIndex(0.5f);
		m_MLReason->SetTextAlignment(TextAlignment::Center);
		elementCount++;

		m_ApplyButton = CreateRef<UIButton>(glm::vec2(-50.0f, -70.0f), glm::vec2(250.0f));
		m_ApplyButton->InitializeButton(manager, elementCount, "Apply", glm::vec2(700.0f, 250.0f));
		m_ApplyButton->SetColor(glm::vec4((2 / 255.0f), (75 / 255.0f), (12 / 255.0f), 1.0f));
		m_ApplyButton->SetTextColor(glm::vec3(1.0f));
		m_ApplyButton->SetZIndex(0.5f);
		m_ApplyButton->AssignFunction([&]()
		{
			Debug::LogInfo("Apply Pressed!");
			m_Runtime->ApplyRecommendation(this);
		});
		elementCount++;

		m_IgnoreButton = CreateRef<UIButton>(glm::vec2(50.0f, -70.0f), glm::vec2(250.0f));
		m_IgnoreButton->InitializeButton(manager, elementCount, "Ignore", glm::vec2(700.0f, 250.0f));
		m_IgnoreButton->SetColor(glm::vec4(0.9f, 0.9f, 0.9f, 1.0f));
		m_IgnoreButton->SetTextColor(glm::vec3(0.0f));
		m_IgnoreButton->SetZIndex(0.5f);
		m_IgnoreButton->AssignFunction([&]()
		{
			Debug::LogInfo("Ignore Pressed!");
			m_Runtime->IgnoreRecommendation(this);
		});
		elementCount++;

		AddElement(m_BG);
		AddElement(m_DeviceTitle);
		AddElement(m_PreBlock);
		AddElement(m_PostBlock);
		AddElement(m_MLReason);
		AddElement(m_ApplyButton);
		AddElement(m_IgnoreButton);

		manager->PushUIElement(m_BG);
		manager->PushUIElement(m_DeviceTitle);
		manager->PushUIElement(m_PreBlock);
		manager->PushUIElement(m_PostBlock);
		manager->PushUIElement(m_MLReason);
		manager->PushUIElement(m_ApplyButton);
		manager->PushUIElement(m_IgnoreButton);
	}
}