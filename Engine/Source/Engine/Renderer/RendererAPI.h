#pragma once
#include "Engine/Core/Core.h"

#include <glm/glm.hpp>

namespace HomeEnergy
{
	class Mesh;
	class Shader;
	class RendererAPI
	{
	public:
		RendererAPI();
		~RendererAPI();

		void BeginRendering();
		void EndRendering();

		void OnImGuiRender();

	private:
		// Test Variables
		Ref<Mesh> m_TestMesh;
		Ref<Shader> m_TestShader;

		glm::vec3 m_Color = glm::vec3(1.0f);
	};
}

