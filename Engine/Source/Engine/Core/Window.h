#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <functional>

namespace HomeEnergy
{

	class Window
	{
	public:
		using EventCallbackFn = std::function<void(Event&)>;

		Window();

		void Init();

		void Update();
		void Render();
		void Close();

		void OnImGuiRender();

		inline void SetEventCallback(const EventCallbackFn& callback) { m_Props.EventCallback = callback; }

		GLFWwindow* GetWindow() { return m_Window; }

		uint32_t GetWidth() { return m_Props.Width; }
		uint32_t GetHeight() { return m_Props.Height; }

		void Maximize();

	private:
		GLFWwindow* m_Window = nullptr;
		struct WindowProps
		{
			std::string Title;
			uint32_t Width, Height;
			uint32_t PositionX, PositionY;
			bool VSync;

			EventCallbackFn EventCallback;
		};
		WindowProps m_Props;
	};
}
