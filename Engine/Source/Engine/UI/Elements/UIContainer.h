#pragma once

#include "HomeEnergy.h"
#include "Engine/UI/UIElement.h"

namespace HomeEnergy
{
	class UIContainer : public UIElement
	{
	public:
		UIContainer() = default;
		UIContainer(glm::vec2 position, glm::vec2 size);
		UIContainer(glm::vec2 position, glm::vec2 size, UUID elementID);
		~UIContainer();

		virtual void Update(float deltaTime) override;
		virtual void Render() override;

		virtual void AddElement(Ref<UIElement> element);
		virtual void RemoveElement(Ref<UIElement> element);
		virtual void RemoveElement(UIElement* element);

		virtual void ClearElements();

		virtual void SetIsHovered(bool hovered) override;
		virtual void SetIsPressed(bool pressed) override;
		virtual void SetIsHidden(bool hidden) override;
		virtual void SetDisableEvents(bool disableEvents) override;

		std::vector<Ref<UIElement>> GetChildren() { return m_Children; }

	protected:
		std::vector<Ref<UIElement>> m_Children;
	};
}