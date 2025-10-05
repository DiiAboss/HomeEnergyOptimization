#include "UIGridContainer.h"

#include "Engine/Renderer/Shader.h"

namespace HomeEnergy
{
	UIGridContainer::UIGridContainer(glm::vec2 position, glm::vec2 size) : UIElement(position, size)
	{
		m_Type = ElementType::Grid;
	}

	void UIGridContainer::Update()
	{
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
			element->SetPosition(glm::vec2(m_Position.x + (m_MaxStep * rowCount), m_Position.y + (m_MaxStep * columnCount)));
			element->SetSize(glm::vec2(m_MaxSize, m_MaxSize));
			rowCount++;
		}
	}

	void UIGridContainer::Render(Ref<Shader> shader)
	{
		
	}

	void UIGridContainer::AddElement(Ref<UIElement> element)
	{
		m_Children.push_back(element);
	}
}