#include "UIBlock.h"
#include "Engine/UI/UIManager.h"
#include "UIImage.h"
#include "UILabel.h"

namespace HomeEnergy
{
    UIBlock::UIBlock(glm::vec2 position, glm::vec2 size)
    {
        m_Type = ElementType::Block;
        m_LocalPosition = position;
        m_WorldPosition = position;
        m_LocalSize = size;
        m_WorldSize = size;
        m_ElementID = UUID();
    }

    UIBlock::UIBlock(glm::vec2 position, glm::vec2 size, UUID elementID)
    {
        m_Type = ElementType::Block;
        m_LocalPosition = position;
        m_WorldPosition = position;
        m_LocalSize = size;
        m_WorldSize = size;
        m_ElementID = elementID;
    }

    UIBlock::~UIBlock()
    {
    }

    void UIBlock::Update(float deltaTime)
    {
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

        {
            glm::vec2 elementPos = m_Data->GetLocalPosition();
            elementPos.x = elementPos.x + m_WorldPosition.x;
            elementPos.y = elementPos.y + m_WorldPosition.y;
            m_Data->SetPosition(elementPos);
        }
    }

    void UIBlock::Render()
    {
        m_Visual->Render();
        m_Label->Render();
        m_Data->Render();
    }

    void UIBlock::InitialzeBlock(Ref<UIManager> manager, int& elementCount, std::string label)
    {
        SetElementIndex(elementCount);
        elementCount++;

        m_Visual = CreateRef<UIImage>(glm::vec2(-10.0f, 15.0f), glm::vec2(m_WorldSize.x + 20.0f, m_WorldSize.y + 20.0f));
        m_Visual->SetImage("Resources/Textures/White.png");
        m_Visual->SetElementIndex(elementCount);
        elementCount++;

        m_Label = CreateRef<UILabel>(glm::vec2(0.0f, 30.0f), glm::vec2(250.0f));
        m_Label->SetText(label);
        m_Label->SetElementIndex(elementCount);
        m_Label->SetZIndex(0.5f);
        m_Label->SetColor(glm::vec3(0.0f));
        m_Label->SetIsBold(true);
        m_Label->SetTextAlignment(TextAlignment::Center);
        elementCount++;

        glm::vec2 dataPosition;
        if (label == "")
            dataPosition = glm::vec2(0.0f, 0.0f);
        else
            dataPosition = glm::vec2(0.0f, -5.0f);

        m_Data = CreateRef<UILabel>(dataPosition, glm::vec2(500.0f));
        m_Data->SetText("");
        m_Data->SetElementIndex(elementCount);
        m_Data->SetZIndex(0.5f);
        m_Data->SetColor(glm::vec3(0.0f));
        m_Data->SetTextAlignment(TextAlignment::Center);
        elementCount++;

        m_Visual->SetParentIndex(this->m_ElementIndex);
        m_Label->SetParentIndex(this->m_ElementIndex);
        m_Data->SetParentIndex(this->m_ElementIndex);

        manager->PushUIElement(m_Label);
        manager->PushUIElement(m_Visual);
        manager->PushUIElement(m_Data);
    }

    void UIBlock::SetBlockText(std::string text)
    {
        m_Data->SetText(text);
    }

    void UIBlock::SetBlockTextColor(glm::vec3 color)
    {
        m_Data->SetColor(color);
    }

    void UIBlock::SetBlockColor(glm::vec4 color)
    {
        m_Visual->SetColor(color);
    }

    void UIBlock::SetIsHidden(bool hidden)
    {
        m_Visual->SetIsHidden(hidden);
        m_Label->SetIsHidden(hidden);
        m_Data->SetIsHidden(hidden);
    }

    void UIBlock::SetDisableEvents(bool disableEvents)
    {
        m_Visual->SetDisableEvents(disableEvents);
        m_Label->SetDisableEvents(disableEvents);
        m_Data->SetDisableEvents(disableEvents);
    }

    void UIBlock::SetZIndex(float zIndex)
    {
        m_Visual->SetZIndex(zIndex);
        m_Label->SetZIndex(zIndex + 0.5f);
        m_Data->SetZIndex(zIndex + 0.5f);
    }
}