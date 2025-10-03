#include "UIElement.h"

#include "Engine/Renderer/Mesh.h"
#include <glad/glad.h>

#include "Engine/Renderer/Shader.h"
#include "Engine/Renderer/Texture.h"

namespace HomeEnergy
{
	UIElement::UIElement(glm::vec2 position, glm::vec2 size)
	{
		m_Position = position;
		m_Size = size;

		m_UIMesh = CreateRef<Mesh>();
		m_UIMesh->CreateQuad(glm::vec2(0.1f));

		m_Texture = CreateRef<Texture>("Resources/Textures/container.jpg");
	}

	void UIElement::Update()
	{
	}

	void UIElement::Render(Ref<Shader> shader)
	{
		glm::mat4 trans = glm::mat4(1.0f);
		trans = glm::translate(glm::mat4(1.0f), glm::vec3(m_Position.x, m_Position.y, 0.0f)) * glm::scale(glm::mat4(1.0f), glm::vec3(m_Size.x, m_Size.y, 0.0f));

		shader->Use();
		shader->SetUniformMat4x4("uTransform", trans);
		m_Texture->Bind(0);
		shader->SetUniformInt("uTexture", 0);
		m_UIMesh->Render();
	}
}