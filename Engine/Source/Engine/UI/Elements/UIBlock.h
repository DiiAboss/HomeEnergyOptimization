#pragma once
#include "HomeEnergy.h"
#include "Engine/UI/UIElement.h"

namespace HomeEnergy
{
	class UIImage;
	class UILabel;
	class UIManager;
	class UIBlock : public UIElement
	{
	public:
		UIBlock(glm::vec2 position, glm::vec2 size);
		UIBlock(glm::vec2 position, glm::vec2 size, UUID elementID);
		~UIBlock();

		virtual void Update(float deltaTime) override;
		virtual void Render() override;

		void InitialzeBlock(Ref<UIManager> manager, int& elementCount, std::string label);

		void SetBlockText(std::string text);
		void SetBlockTextColor(glm::vec3 color);
		void SetBlockColor(glm::vec4 color);

		virtual void SetIsHidden(bool hidden) override;
		virtual void SetDisableEvents(bool disableEvents) override;
		virtual void SetZIndex(float zIndex) override;

	private:
		Ref<UIImage> m_Visual;
		Ref<UILabel> m_Label;
		Ref<UILabel> m_Data;
	};
}

