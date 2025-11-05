#include "UIContainer.h"

namespace HomeEnergy
{
	UIContainer::UIContainer(glm::vec2 position, glm::vec2 size)
	{
		m_Type = ElementType::Container;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_LocalSize = size;
		m_WorldSize = size;
		m_ElementID = UUID();
	}

	UIContainer::UIContainer(glm::vec2 position, glm::vec2 size, UUID elementID)
	{
		m_Type = ElementType::Container;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_LocalSize = size;
		m_WorldSize = size;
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

	void UIContainer::Update(float deltaTime)
	{
		UIElement::Update(deltaTime);

		// Position elements
		for (auto element : m_Children)
		{
			glm::vec2 elementPos = element->GetLocalPosition();
			elementPos.x = elementPos.x + m_WorldPosition.x;
			elementPos.y = elementPos.y + m_WorldPosition.y;
			element->SetPosition(elementPos);
		}

		//// Scale elements
		//for (auto element : m_Children)
		//{
		//	glm::vec2 elementScale = element->GetLocalSize();
		//	elementScale.x = m_WorldSize.x;
		//	elementScale.y = m_WorldSize.y;
		//	element->SetSize(elementScale);
		//}
	}

	void UIContainer::Render()
	{
		// Render elements
		for (auto element : m_Children)
		{
			element->Render();
		}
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

	bool UIContainer::RemoveElement(UIElement* element)
	{
		for (size_t i = 0; i < m_Children.size(); i++)
		{
			if (element)
			{
				if (element->GetElementID() == m_Children[i]->GetElementID())
				{
					element->SetParentIndex(-1);
					m_Children.erase(m_Children.begin() + i);
					element = nullptr;
					return true;
				}
			}
		}

		return false;
	}

	void UIContainer::ClearElements()
	{
		for (auto element : m_Children)
		{
			element.reset();
		}

		m_Children.clear();
	}

	void UIContainer::SetIsHovered(bool hovered)
	{
		m_IsHovered = hovered;
		for (auto element : m_Children)
		{
			element->SetIsHovered(hovered);
		}
	}

	void UIContainer::SetIsPressed(bool pressed)
	{
		m_IsHovered = pressed;
		for (auto element : m_Children)
		{
			element->SetIsPressed(pressed);
		}
	}

	void UIContainer::SetIsHidden(bool hidden)
	{
		m_IsHidden = hidden;
		for (auto element : m_Children)
		{
			element->SetIsHidden(hidden);
		}
	}

	void UIContainer::SetDisableEvents(bool disableEvents)
	{
		m_DisableEvents = disableEvents;
		for (auto element : m_Children)
		{
			element->SetDisableEvents(disableEvents);
		}
	}
}