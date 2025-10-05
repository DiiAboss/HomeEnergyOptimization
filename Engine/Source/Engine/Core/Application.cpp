#include "Application.h"

#include "Window.h"

#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>
#include "DataReader.h"

#include "../../../../Editor/Source/Editor/EditorLayer.h"
#include "../../../../Runtime/Source/Runtime/RuntimeLayer.h"

#include "Engine/Renderer/Framebuffer.h"
#include "Engine/Renderer/RendererAPI.h"

namespace HomeEnergy
{
	Application* Application::s_AppInstance = nullptr;

	Application::Application()
	{
		s_AppInstance = this;

		m_Window = CreateRef<Window>();
		m_Window->Init();

		// Wipe old debug data
		std::ofstream ofs("HomeEnergy.log", std::ios::trunc);

		Debug::Log(LogType::Info, "Test Info");
		Debug::Log(LogType::Warning, "Test Warning");
		Debug::Log(LogType::Error, "Test Error new words");

		DataReader reader("Resources/Data/data.csv");

		// Attach Layers
#ifdef ENERGY_DEBUG
		// Create Editor Layer
		m_EditorLayer = new EditorLayer("Editor");
		m_Layers.push_back(m_EditorLayer);
#endif
		// Add App Layer
		m_Layers.push_back(new RuntimeLayer("Runtime"));

		for (auto layer : m_Layers)
		{
			layer->OnAttach();
		}

		m_RendererAPI = new RendererAPI();

		FramebufferSpecification fbSpec;
		fbSpec.Attachments = { FramebufferTextureFormat::RGBA8, FramebufferTextureFormat::RED_INTEGER, FramebufferTextureFormat::Depth };
		fbSpec.Width = Application::Get().GetWindow()->GetWidth();
		fbSpec.Height = Application::Get().GetWindow()->GetHeight();
		m_Framebuffer = CreateRef<Framebuffer>(fbSpec);
	}

	void Application::Run()
	{
		while (m_Running)
		{
			if (glfwWindowShouldClose(m_Window->GetWindow()))
			{
				Close();
				return;
			}

			m_Window->Update();

			for (auto layer : m_Layers)
			{
				layer->OnUpdate();
			}

			//m_Framebuffer->Bind();

			m_Window->Render();
			//m_Framebuffer->ClearAttachment(1, -1);
			// Start ImGui Frame
			m_RendererAPI->BeginRendering();

			for (auto layer : m_Layers)
			{
				layer->OnRender();
			}

#ifdef ENERGY_DEBUG
			m_EditorLayer->ImGuiStart();
			// Draw all ImGui windows under here

			for (auto layer : m_Layers)
			{
				layer->OnImGuiRender();
			}

			//ImGui::Begin("Viewport");

			//ImVec2 viewportPanelSize = ImGui::GetContentRegionAvail();
			//glm::vec2 viewportSize = { viewportPanelSize.x, viewportPanelSize.y };

			//uint32_t textureID = Application::Get().GetFramebuffer()->GetColorAttachmentRendererID(0);
			//ImGui::Image((void*)textureID, ImVec2{ viewportSize.x, viewportSize.y }, ImVec2{ 0, 1 }, ImVec2{ 1, 0 });

			//ImGui::End();
			
			m_RendererAPI->OnImGuiRender();

			// Render all ImGui windows
			m_EditorLayer->ImGuiEnd();
#endif
			//m_Framebuffer->Unbind();

			glfwSwapBuffers(Application::Get().GetWindow()->GetWindow());
			glfwPollEvents();
		}
	}

	void Application::Close()
	{
		for (auto layer : m_Layers)
		{
			layer->OnDetach();
			delete layer;
		}
	}

	Application* CreateApplication()
	{
		return new Application();
	}
}