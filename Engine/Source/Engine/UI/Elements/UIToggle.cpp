#include "UIToggle.h"
#include "Engine/UI/UIManager.h"
#include "UIImage.h"

namespace HomeEnergy
{
    UIToggle::UIToggle(glm::vec2 position, glm::vec2 size)
    {
        m_Type = ElementType::Toggle;
        m_LocalPosition = position;
        m_WorldPosition = position;
        m_LocalSize = size;
        m_WorldSize = size;
        m_ElementID = UUID();
    }

    void UIToggle::Initialize(Ref<UIManager> manager, int& elementCount)
    {
        SetElementIndex(elementCount);
        elementCount++;

        // background
        m_TrackBackground = CreateRef<UIImage>(glm::vec2(30.0f, 0.0f), glm::vec2(m_WorldSize.x * 1.4f, m_WorldSize.y * 0.8f));
        m_TrackBackground->SetImage("Resources/Textures/White.png");
        m_TrackBackground->SetElementIndex(elementCount);
        elementCount++;

        // knob
        float knobSize = m_WorldSize.y * 0.6f;
        m_Knob = CreateRef<UIImage>(
            glm::vec2(-m_WorldSize.x * 0.3f, 0.0f),
            glm::vec2(knobSize, knobSize)
            );
        m_Knob->SetImage("Resources/Textures/White.png");
        m_Knob->SetElementIndex(elementCount);
        m_Knob->SetZIndex(0.5f);
        elementCount++;

        // Set parent
        m_TrackBackground->SetParentIndex(this->m_ElementIndex);
        m_Knob->SetParentIndex(this->m_ElementIndex);

        // Add to manager
        manager->PushUIElement(m_TrackBackground);
        manager->PushUIElement(m_Knob);
    }

    void UIToggle::SetState(bool isOn)
    {
        m_IsOn = isOn;
        //m_AnimationProgress = isOn ? 1.0f : 0.0f;
    }

    void UIToggle::SetOnToggle(std::function<void(bool)> callback)
    {
        m_OnToggleCallback = callback;
    }

    void UIToggle::Update(float deltaTime)
    {
        UIElement::Update(deltaTime);

        // animate
        float targetProgress = m_IsOn ? 1.0f : 0.0f;
        if (m_AnimationProgress != targetProgress)
        {
            float direction = (targetProgress > m_AnimationProgress) ? 1.0f : -1.0f;
            m_AnimationProgress += direction * m_AnimationSpeed * deltaTime;

            if (direction > 0 && m_AnimationProgress > targetProgress)
                m_AnimationProgress = targetProgress;
            else if (direction < 0 && m_AnimationProgress < targetProgress)
                m_AnimationProgress = targetProgress;
        }

        // position track background
        {
            glm::vec2 elementPos = m_TrackBackground->GetLocalPosition();
            elementPos.x = elementPos.x + m_WorldPosition.x;
            elementPos.y = elementPos.y + m_WorldPosition.y;
            m_TrackBackground->SetPosition(elementPos);
        }

        // position knob
        {
            float knobOffset = (100 * 0.6f * m_AnimationProgress);

            glm::vec2 elementPos = m_Knob->GetLocalPosition();
            elementPos.x = knobOffset + m_WorldPosition.x;
            elementPos.y = m_WorldPosition.y;
            m_Knob->SetPosition(elementPos);
        }
    }


    void UIToggle::Render()
    {
        m_TrackBackground->SetColor(GetTrackColor());
        m_Knob->SetColor(GetKnobColor());
        m_TrackBackground->Render();
        m_Knob->Render();

    }

    void UIToggle::OnPressed()
    {
        m_IsOn = !m_IsOn;

        if (m_OnToggleCallback)
        {
            m_OnToggleCallback(m_IsOn);
        }
    }

    void UIToggle::SetIsHovered(bool hovered)
    {
        m_IsHovered = hovered;
        m_TrackBackground->SetIsHovered(hovered);
        m_Knob->SetIsHovered(hovered);
    }

    void UIToggle::SetIsPressed(bool pressed)
    {
        m_IsPressed = pressed;
        m_TrackBackground->SetIsPressed(pressed);
        m_Knob->SetIsPressed(pressed);
    }

    void UIToggle::SetIsHidden(bool hidden)
    {
        m_IsHidden = hidden;
        m_TrackBackground->SetIsHidden(hidden);
        m_Knob->SetIsHidden(hidden);
    }

    void UIToggle::SetDisableEvents(bool disableEvents)
    {
        m_DisableEvents = disableEvents;
        m_TrackBackground->SetDisableEvents(disableEvents);
        m_Knob->SetDisableEvents(disableEvents);
    }

    void UIToggle::SetZIndex(float zIndex)
    {
        m_TrackBackground->SetZIndex(zIndex);
        m_Knob->SetZIndex(zIndex + 0.5f);
    }

    // Getter for state
    glm::vec4 UIToggle::GetTrackColor() const
    {
        if (m_IsOn)
            return glm::vec4(0.2f, 0.7f, 0.3f, 1.0f); // Green
        else
            return glm::vec4(0.3f, 0.3f, 0.3f, 1.0f); // Gray
    }

    glm::vec4 UIToggle::GetKnobColor() const
    {
        return glm::vec4(1.0f, 1.0f, 1.0f, 1.0f); // White
    }
}