#pragma once
#include "Engine/Core/Core.h"

#include <glm/glm.hpp>

namespace HomeEnergy
{
	class Mesh;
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

		unsigned int vertexShader;
		unsigned int fragmentShader;
		unsigned int shaderProgram;

		glm::vec3 m_Color;
	};
}

