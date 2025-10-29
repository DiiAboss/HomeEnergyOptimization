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

#include "Engine/Audio/SoundDevice.h"

namespace HomeEnergy
{
#define BIND_EVENT_FN(x) std::bind(&Application::x, this, std::placeholders::_1)

	Application* Application::s_AppInstance = nullptr;

	Application::Application()
	{
		s_AppInstance = this;

		m_SoundDevice = CreateRef<SoundDevice>();

		m_Window = CreateRef<Window>();
		m_Window->Init();
		BindEvents();
		m_Window->Maximize();

		// Wipe old debug data
		std::ofstream ofs("HomeEnergy.log", std::ios::trunc);

		// Attach Layers
		// Create Editor Layer
		m_EditorLayer = new EditorLayer("Editor");
		m_Layers.push_back(m_EditorLayer);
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

			SoundDevice::Get().Update();

			// Calculate deltTime
			float time = (float)glfwGetTime(); // TODO: Platform: GetTime()

			m_DeltaTime = time - m_LastFrameTime;
			m_LastFrameTime = time;

			m_Window->Update();

			for (auto layer : m_Layers)
			{
				layer->OnUpdate(m_DeltaTime);
			}

			m_EditorLayer->ImGuiStart();

			m_Window->Render();
			// Start ImGui Frame
			m_RendererAPI->BeginRendering();

			for (auto layer : m_Layers)
			{
				layer->OnRender();
			}

			for (auto layer : m_Layers)
			{
				layer->OnImGuiRender();
			}

			m_RendererAPI->OnImGuiRender();

			ImGui::PopStyleVar();

			ImGui::End();

			// Render all ImGui windows
			m_EditorLayer->ImGuiEnd();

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

	void Application::BindEvents()
	{
		m_Window->SetEventCallback(BIND_EVENT_FN(OnEvent));
	}

	void Application::OnEvent(Event& e)
	{
		EventDispatcher dispatcher(e);
		dispatcher.Dispatch<WindowResizeEvent>(BIND_EVENT_FN(OnWindowResize));

		for (auto layer : m_Layers)
		{
			layer->OnEvent(e);
		}
	}

	bool Application::OnWindowResize(WindowResizeEvent& e)
	{
		return true;
	}

	Application* CreateApplication()
	{
		return new Application();
	}
}