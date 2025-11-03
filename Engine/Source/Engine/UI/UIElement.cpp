#include "UIElement.h"

#include "Engine/Renderer/Mesh.h"
#include <glad/glad.h>

#include "Engine/Renderer/Shader.h"
#include "Engine/Renderer/Texture.h"

namespace HomeEnergy
{
	UIElement::UIElement(glm::vec2 position, glm::vec2 size)
	{
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_LocalSize = size;
		m_WorldSize = size;
		m_ElementID = UUID();
	}

	UIElement::UIElement(glm::vec2 position, glm::vec2 size, UUID elementID)
	{
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_LocalSize = size;
		m_WorldSize = size;
		m_ElementID = elementID;
	}

	void UIElement::Update(float deltaTime)
	{
		if (m_IsPressed)
		{
			m_SelectAnimTimer += 1 * deltaTime;

			if (m_SelectAnimTimer >= m_SelectAnimTime)
			{
				m_SelectAnimTimer = 0.0f;
				m_IsPressed = false;
			}
		}
	}

	void UIElement::Render(Ref<Shader> shader)
	{
		
	}
}