#pragma once
#include "HomeEnergy.h"

#include <glm/glm.hpp>

namespace HomeEnergy
{
	class Shader
	{
	public:
		Shader(std::filesystem::path vertexPath, std::filesystem::path fragmentPath);

		void Use();

		// Uniforms
		void SetUniformVector3(std::string name, glm::vec3 value);

	private:
		unsigned int m_RendererID;
	};
}

