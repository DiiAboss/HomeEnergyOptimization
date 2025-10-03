#pragma once
#include "HomeEnergy.h"
#include <glm/glm.hpp>

namespace HomeEnergy
{
	class Mesh;
	class Texture;
	class Shader;
	class UIElement
	{
	public:
		UIElement() = default;
		UIElement(glm::vec2 position, glm::vec2 size);

		virtual void Update();
		virtual void Render(Ref<Shader> shader);

		glm::vec2 m_Position;
		glm::vec2 m_Size;
	private:
		Ref<Mesh> m_UIMesh;
		Ref<Texture> m_Texture;
	};
}
