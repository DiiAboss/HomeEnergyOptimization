#include "RendererAPI.h"
#include <glad/glad.h>

#include "HomeEnergy.h"

#include "Mesh.h"
#include "Shader.h"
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
		m_TestShader = CreateRef<Shader>("Editor/Resources/Shaders/basic.vert", "Editor/Resources/Shaders/basic.frag");
		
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

		m_TestShader->Use();
		m_TestShader->SetUniformVector3("uColor", m_Color);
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