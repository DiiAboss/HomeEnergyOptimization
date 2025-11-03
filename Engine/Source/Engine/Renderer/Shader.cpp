#include "Shader.h"
#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>

namespace HomeEnergy
{
	Shader::Shader(std::filesystem::path vertexPath, std::filesystem::path fragmentPath)
	{
		unsigned int vertexShader;
		unsigned int fragmentShader;
	
		std::string vertexCode;
		std::string fragmentCode;
		std::ifstream vShaderFile;
		std::ifstream fShaderFile;

		vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
		fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
		try
		{
			// open files
			vShaderFile.open(vertexPath);
			fShaderFile.open(fragmentPath);
			std::stringstream vShaderStream, fShaderStream;
			// read file's buffer contents into streams
			vShaderStream << vShaderFile.rdbuf();
			fShaderStream << fShaderFile.rdbuf();
			// close file handlers
			vShaderFile.close();
			fShaderFile.close();
			// convert stream into string
			vertexCode = vShaderStream.str();
			fragmentCode = fShaderStream.str();
		}
		catch (std::ifstream::failure e)
		{
			Debug::Log(LogType::Error, "Shader file not found, or was empty.");
		}

		const char* vShaderCode = vertexCode.c_str();
		const char* fShaderCode = fragmentCode.c_str();

		vertexShader = glCreateShader(GL_VERTEX_SHADER);
		if (vertexShader == 0)
		{
			Debug::Log(LogType::Error, "Failed to create vertex shader.");
		}
		glShaderSource(vertexShader, 1, &vShaderCode, NULL);
		glCompileShader(vertexShader);

		fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
		if (fragmentShader == 0)
		{
			Debug::Log(LogType::Error, "Failed to create fragment shader.");
		}
		glShaderSource(fragmentShader, 1, &fShaderCode, NULL);
		glCompileShader(fragmentShader);

		m_RendererID = glCreateProgram();
		glAttachShader(m_RendererID, vertexShader);
		glAttachShader(m_RendererID, fragmentShader);
		glLinkProgram(m_RendererID);
		GLint success = 0;
		glGetProgramiv(m_RendererID, GL_LINK_STATUS, &success);
		if (!success)
		{
			GLint logLength = 0;
			glGetProgramiv(m_RendererID, GL_INFO_LOG_LENGTH, &logLength);
			std::vector<char> log(logLength);
			glGetProgramInfoLog(m_RendererID, logLength, nullptr, log.data());
			std::cerr << "Shader link error:\n" << log.data() << std::endl;
		}
		glUseProgram(m_RendererID);
		glDeleteShader(vertexShader);
		glDeleteShader(fragmentShader);
	}

	void Shader::Use()
	{
		glUseProgram(m_RendererID);
	}

	void Shader::SetUniformInt(std::string name, int value)
	{
		GLint location = glGetUniformLocation(m_RendererID, name.c_str());
		glUniform1i(location, value);
	}

	void Shader::SetUniformFloat(std::string name, float value)
	{
		GLint location = glGetUniformLocation(m_RendererID, name.c_str());
		glUniform1f(location, value);
	}

	void Shader::SetUniformVector3(std::string name, glm::vec3 value)
	{
		GLint location = glGetUniformLocation(m_RendererID, name.c_str());
		glUniform3fv(location, 1, &value[0]);
	}

	void Shader::SetUniformVector4(std::string name, glm::vec4 value)
	{
		GLint location = glGetUniformLocation(m_RendererID, name.c_str());
		glUniform4fv(location, 1, &value[0]);
	}

	void Shader::SetUniformMat4x4(std::string name, glm::mat4 value)
	{
		GLint location = glGetUniformLocation(m_RendererID, name.c_str());
		glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));
	}
}