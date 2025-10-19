#include "UIContainer.h"

namespace HomeEnergy
{
	UIContainer::UIContainer(glm::vec2 position, glm::vec2 size)
	{
		m_Type = ElementType::Container;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_Size = size;
		m_ElementID = UUID();
	}

	UIContainer::UIContainer(glm::vec2 position, glm::vec2 size, UUID elementID)
	{
		m_Type = ElementType::Container;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_Size = size;
		m_ElementID = elementID;
	}

	UIContainer::~UIContainer()
	{
		for (auto element : m_Children)
		{
			element.reset();
		}

		m_Children.clear();
	}

	void UIContainer::Update()
	{
		// Position elements
		for (auto element : m_Children)
		{
			glm::vec2 elementPos = element->GetLocalPosition();
			elementPos.x = elementPos.x + m_WorldPosition.x;
			elementPos.y = elementPos.y + m_WorldPosition.y;
			element->SetPosition(elementPos);
		}
	}

	void UIContainer::Render(Ref<Shader> shader)
	{
	}

	void UIContainer::AddElement(Ref<UIElement> element)
	{
		element->SetParentIndex(this->m_ElementIndex);
		m_Children.push_back(element);
	}

	void UIContainer::RemoveElement(Ref<UIElement> element)
	{
		for (size_t i = 0; i < m_Children.size(); i++)
		{
			if (element->GetElementID() == m_Children[i]->GetElementID())
			{
				element->SetParentIndex(-1);
				m_Children.erase(m_Children.begin() + i);
				return;
			}
		}
	}

	void UIContainer::ClearElements()
	{
		for (auto element : m_Children)
		{
			element.reset();
		}

		m_Children.clear();
	}
}