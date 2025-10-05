#include "UIContainer.h"

namespace HomeEnergy
{
	UIContainer::UIContainer(glm::vec2 position, glm::vec2 size)
	{
	}

	UIContainer::UIContainer(glm::vec2 position, glm::vec2 size, UUID elementID)
	{
	}

	void UIContainer::Update()
	{
	}

	void UIContainer::Render(Ref<Shader> shader)
	{
	}

	void UIContainer::AddElement(Ref<UIElement> element)
	{
		m_Children.push_back(element);
	}
}