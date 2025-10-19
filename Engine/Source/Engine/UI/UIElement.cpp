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
		m_Size = size;
		m_ElementID = UUID();
	}

	UIElement::UIElement(glm::vec2 position, glm::vec2 size, UUID elementID)
	{
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_Size = size;
	}

	void UIElement::Update()
	{

	}

	void UIElement::Render(Ref<Shader> shader)
	{
		
	}
}