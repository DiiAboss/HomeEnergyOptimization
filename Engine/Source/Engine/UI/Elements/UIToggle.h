#pragma once
#include "HomeEnergy.h"
#include "Engine/UI/UIElement.h"

namespace HomeEnergy
{
    class UIManager;
    class UIImage;

    class UIToggle : public UIElement
    {
    public:
        UIToggle(glm::vec2 position, glm::vec2 size);

        void Initialize(Ref<UIManager> manager, int& elementCount);
        void SetState(bool isOn);
        void SetOnToggle(std::function<void(bool)> callback);
        bool GetState() const { return m_IsOn; }
        void OnPressed();

        virtual void Update(float deltaTime) override;
        virtual void Render(Ref<Shader> shader) override;
        virtual void SetIsHovered(bool hovered) override;
        virtual void SetIsPressed(bool pressed) override;
        virtual void SetIsHidden(bool hidden) override;
        virtual void SetDisableEvents(bool disableEvents) override;
        virtual void SetZIndex(float zIndex) override;

        // For UIManager to access when rendering
        glm::vec4 GetTrackColor() const;
        glm::vec4 GetKnobColor() const;
        Ref<UIImage> GetTrack() const { return m_TrackBackground; }
        Ref<UIImage> GetKnob() const { return m_Knob; }

    private:
        bool m_IsOn = false;
        std::function<void(bool)> m_OnToggleCallback;

        // Child elements
        Ref<UIImage> m_TrackBackground;
        Ref<UIImage> m_Knob;

        float m_AnimationProgress = 0.0f;
        float m_AnimationSpeed = 8.0f;
    };
}