#include "RendererAPI.h"
#include <glad/glad.h>

#include "HomeEnergy.h"

#include "Mesh.h"
#include <imgui.h>

namespace HomeEnergy
{
	void APIENTRY OpenGLMessageCallback(
		unsigned source,
		unsigned type,
		unsigned id,
		unsigned severity,
		int length,
		const char* message,
		const void* userParam)
	{
		switch (severity)
		{
			case GL_DEBUG_SEVERITY_HIGH:         Debug::Log(LogType::Error, message); return;
			case GL_DEBUG_SEVERITY_MEDIUM:       Debug::Log(LogType::Error, message); return;
			//case GL_DEBUG_SEVERITY_LOW:          Debug::Log(LogType::Warning, message); return;
			//case GL_DEBUG_SEVERITY_NOTIFICATION: Debug::Log(LogType::Info, message); return;
		}
	}

	RendererAPI::RendererAPI()
	{
		Debug::Log(LogType::Info, "Initializing OpenGL");

#ifdef ENERGY_DEBUG
		glEnable(GL_DEBUG_OUTPUT);
		glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
		glDebugMessageCallback(OpenGLMessageCallback, nullptr);

		glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, NULL, GL_TRUE);
#endif


		// Test Stuff

		const char* vertexShaderSource = "#version 330 core\n"
			"layout (location = 0) in vec3 aPos;\n"
			"layout (location = 2) in vec2 aTexCoord;\n"
			"void main()\n"
			"{\n"
			"   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
			"}\0";
		vertexShader = glCreateShader(GL_VERTEX_SHADER);
		glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
		glCompileShader(vertexShader);

		const char* fragmentShaderSource = "#version 330 core\n"
			"out vec4 FragColor;\n"
			"uniform vec3 uColor;\n"
			"void main()\n"
			"{\n"
			"   FragColor = vec4(uColor, 1.0f);\n"
			"}\0";
		fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
		glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
		glCompileShader(fragmentShader);

		shaderProgram = glCreateProgram();
		glAttachShader(shaderProgram, vertexShader);
		glAttachShader(shaderProgram, fragmentShader);
		glLinkProgram(shaderProgram);
		glUseProgram(shaderProgram);
		glDeleteShader(vertexShader);
		glDeleteShader(fragmentShader);

		m_TestMesh = CreateRef<Mesh>();
		m_TestMesh->CreateQuad(glm::vec2(0.25f, 0.25f));
	}

	RendererAPI::~RendererAPI()
	{

	}

	void RendererAPI::BeginRendering()
	{
		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		glUniform3fv(glGetUniformLocation(shaderProgram, "uColor"), 1, &m_Color[0]);
		m_TestMesh->Render();
	}

	void RendererAPI::EndRendering()
	{

	}

	void RendererAPI::OnImGuiRender()
	{
		ImGui::Begin("Test Window");

		ImGui::ColorPicker3("Color", &m_Color[0]);

		ImGui::End();
	}
}