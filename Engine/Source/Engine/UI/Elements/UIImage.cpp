#include "UIImage.h"
#include <glm/glm.hpp>
#include <glm/ext/matrix_transform.hpp>

#include "Engine/Renderer/Mesh.h"
#include "Engine/Renderer/Shader.h"
#include "Engine/Renderer/Texture.h"

namespace HomeEnergy
{
	UIImage::UIImage(glm::vec2 position, glm::vec2 size)
	{
		m_ImagePath = "Resources/Textures/container.jpg";
		m_Texture = CreateRef<Texture>("Resources/Textures/container.jpg"); // Temporary
		m_UIMesh = CreateRef<Mesh>();
		m_UIMesh->CreateQuad(glm::vec2(0.1f));
		m_Type = ElementType::Image;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_LocalSize = size;
		m_WorldSize = size;
		m_ElementID = UUID();
	}

	UIImage::UIImage(glm::vec2 position, glm::vec2 size, UUID elementID)
	{
		m_ImagePath = "Resources/Textures/container.jpg";
		m_Texture = CreateRef<Texture>("Resources/Textures/container.jpg"); // Temporary
		m_UIMesh = CreateRef<Mesh>();
		m_UIMesh->CreateQuad(glm::vec2(0.1f));
		m_Type = ElementType::Image;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_LocalSize = size;
		m_WorldSize = size;
		m_ElementID = elementID;
	}

	UIImage::UIImage(glm::vec2 position, glm::vec2 size, std::filesystem::path path)
	{
		m_ImagePath = path;
		m_Texture = CreateRef<Texture>(path);
		m_UIMesh = CreateRef<Mesh>();
		m_UIMesh->CreateQuad(glm::vec2(0.1f));
		m_Type = ElementType::Image;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_LocalSize = size;
		m_WorldSize = size;
		m_ElementID = UUID();
	}

	UIImage::~UIImage()
	{
		m_UIMesh.reset();
		m_Texture.reset();
	}

	void UIImage::Update(float deltaTime)
	{
		UIElement::Update(deltaTime);
	}

	void UIImage::Render(Ref<Shader> shader)
	{
		glm::mat4 trans = glm::mat4(1.0f);
		trans = glm::translate(glm::mat4(1.0f), glm::vec3(m_WorldPosition.x, m_WorldPosition.y, m_ZIndex)) * glm::scale(glm::mat4(1.0f), glm::vec3(m_WorldSize.x, m_WorldSize.y, 1.0f));

		shader->SetUniformMat4x4("uTransform", trans);
		m_Texture->Bind(0);
		shader->SetUniformInt("uTexture", 0);
		m_UIMesh->Render(m_ElementIndex);
	}

	void UIImage::SetImage(std::filesystem::path path)
	{
		m_ImagePath = path;
		m_Texture = CreateRef<Texture>(path);
	}

	void UIImage::SetImage(Ref<Texture> image)
	{
		m_ImagePath = "";
		m_Texture = image;
	}
}