#pragma once
#include "Core.h"
#include "HomeEnergy.h"
#include "Engine/Events/Event.h"
#include "Engine/Events/ApplicationEvent.h"

namespace HomeEnergy
{
	class Framebuffer;
	class Layer;
	class Window;
	class EditorLayer;
	class RendererAPI;
	class SoundDevice;
	class Application
	{
	public:
		/// <summary>
		/// Application constructor
		/// </summary>
		Application();

		/// <summary>
		/// Run function, this is the main program run.
		/// </summary>
		void Run();

		/// <summary>
		/// This function will run when the application is closed. Used to correctly clean up memory
		/// </summary>
		void Close();

		void BindEvents();
		virtual void OnEvent(Event& e);

		inline static Application& Get() { return *s_AppInstance; }
		Ref<Window> GetWindow() { return m_Window; }
		Ref<Framebuffer> GetFramebuffer() { return m_Framebuffer; }
		RendererAPI* GetRendererAPI() { return m_RendererAPI; }

	private:

		bool OnWindowResize(WindowResizeEvent& e);

		Ref<Window> m_Window = nullptr;
		bool m_Running = true;

		Ref<SoundDevice> m_SoundDevice = nullptr;

		EditorLayer* m_EditorLayer = nullptr;
		std::vector<Layer*> m_Layers;

		RendererAPI* m_RendererAPI = nullptr;
		Ref<Framebuffer> m_Framebuffer;

		float m_LastFrameTime = 0.0f;
		float m_DeltaTime = 0.0f;

		static Application* s_AppInstance;
	};

	/// <summary>
	/// To be defined. Creates the singleton application pointer
	/// </summary>
	/// <returns>An application pointer</returns>
	Application* CreateApplication();
}

