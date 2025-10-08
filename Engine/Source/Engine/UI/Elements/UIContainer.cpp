#include "UIContainer.h"

namespace HomeEnergy
{
	UIContainer::UIContainer(glm::vec2 position, glm::vec2 size)
	{
		m_Type = ElementType::Container;
		m_Position = position;
		m_Size = size;
		m_ElementID = UUID();
	}

	UIContainer::UIContainer(glm::vec2 position, glm::vec2 size, UUID elementID)
	{
		m_Type = ElementType::Container;
		m_Position = position;
		m_Size = size;
		m_ElementID = elementID;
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