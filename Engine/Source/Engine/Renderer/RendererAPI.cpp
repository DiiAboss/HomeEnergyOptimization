#include "RendererAPI.h"
#include <glad/glad.h>

#include "HomeEnergy.h"

#include "Mesh.h"
#include "Shader.h"
#include <imgui.h>

#include "Framebuffer.h"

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

		// OpenGL state
		// ------------
		glEnable(GL_CULL_FACE);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LESS);
	}

	RendererAPI::~RendererAPI()
	{

	}

	void RendererAPI::BeginRendering()
	{

	}

	void RendererAPI::EndRendering()
	{

	}

	void RendererAPI::OnImGuiRender()
	{

	}
}