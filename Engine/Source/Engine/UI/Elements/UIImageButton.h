#pragma once
#include "HomeEnergy.h"
#include "Engine/UI/UIElement.h"

namespace HomeEnergy
{
	class UIImage;
	class UILabel;
	class UIManager;
	class Texture;
	class UIImageButton : public UIElement
	{
	public:
		UIImageButton(glm::vec2 position, glm::vec2 size);
		UIImageButton(glm::vec2 position, glm::vec2 size, UUID elementID);

		virtual void Update(float deltaTime) override;
		virtual void Render() override;

		void InitializeImageButton(Ref<UIManager> manager, int& elementCount);

		void AssignImageFunction(std::function<void()> func);
		void OnImagePressed();

		virtual void SetIsHovered(bool hovered) override;
		virtual void SetIsPressed(bool pressed) override;
		virtual void SetIsHidden(bool hidden) override;
		virtual void SetDisableEvents(bool disableEvents) override;
		virtual void SetZIndex(float zIndex) override;

		void SetImageColor(glm::vec4 color);
		void SetButtonImage(std::filesystem::path path);
		void SetButtonImage(Ref<Texture> image);

	private:
		glm::vec4 m_OriginalColor = glm::vec4(1.0f);

		Ref<UIImage> m_Visual;
		std::function<void()> m_Callback;
	};
}

