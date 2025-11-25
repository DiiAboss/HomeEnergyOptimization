#pragma once
#include "HomeEnergy.h"
#include "Engine/UI/UIElement.h"

namespace HomeEnergy
{
	class UIImage;
	class UILabel;
	class UIManager;
	class UIButton : public UIElement
	{
	public:
		UIButton(glm::vec2 position, glm::vec2 size);
		UIButton(glm::vec2 position, glm::vec2 size, UUID elementID);

		virtual void Update(float deltaTime) override;
		virtual void Render() override;

		void InitializeButton(Ref<UIManager> manager, int& elementCount, std::string buttonLabel, glm::vec2 buttonSize);

		void AssignFunction(std::function<void()> func);
		void OnPressed();

		virtual void SetIsHovered(bool hovered) override;
		virtual void SetIsPressed(bool pressed) override;
		virtual void SetIsHidden(bool hidden) override;
		virtual void SetDisableEvents(bool disableEvents) override;
		virtual void SetZIndex(float zIndex) override;

		void SetColor(glm::vec4 color);
		void SetTextColor(glm::vec3 color);

	private:
		glm::vec4 m_OriginalColor = glm::vec4(1.0f);

		Ref<UIImage> m_Visual;
		Ref<UILabel> m_Label;
		std::function<void()> m_Callback;
	};
}