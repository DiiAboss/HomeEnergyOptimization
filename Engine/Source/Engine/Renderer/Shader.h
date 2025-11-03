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
		void SetUniformInt(std::string name, int value);
		void SetUniformFloat(std::string name, float value);
		void SetUniformVector3(std::string name, glm::vec3 value);
		void SetUniformVector4(std::string name, glm::vec4 value);
		void SetUniformMat4x4(std::string name, glm::mat4 value);

	private:
		unsigned int m_RendererID;
	};
}

