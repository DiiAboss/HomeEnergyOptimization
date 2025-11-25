#include "UIGridContainer.h"

#include "Engine/Renderer/Shader.h"

namespace HomeEnergy
{
	UIGridContainer::UIGridContainer(glm::vec2 position, glm::vec2 size)
	{
		m_Type = ElementType::Grid;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_LocalSize = size;
		m_WorldSize = size;
		m_ElementID = UUID();
	}

	UIGridContainer::UIGridContainer(glm::vec2 position, glm::vec2 size, UUID elementID)
	{
		m_Type = ElementType::Grid;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_LocalSize = size;
		m_WorldSize = size;
		m_ElementID = elementID;
	}

	UIGridContainer::~UIGridContainer()
	{
		for (auto element : m_Children)
		{
			element.reset();
		}

		m_Children.clear();
	}

	void UIGridContainer::Update(float deltaTime)
	{
		UIContainer::Update(deltaTime);

		glm::vec2 currentPos = glm::vec2(0.0f);
		int columnCount = 0;
		int rowCount = 0;

		// Position elements
		for (auto element : m_Children)
		{
			if (rowCount >= m_Columns)
			{
				columnCount++;
				rowCount = 0;
			}
			element->SetPosition(glm::vec2(m_WorldPosition.x + (m_MaxStep * rowCount), m_WorldPosition.y - (m_MaxStep * columnCount)));
			element->SetSize(glm::vec2(m_MaxSize, m_MaxSize));
			rowCount++;
		}
	}

	void UIGridContainer::Render()
	{
		// Render elements
		for (auto element : m_Children)
		{
			element->Render();
		}
	}
}