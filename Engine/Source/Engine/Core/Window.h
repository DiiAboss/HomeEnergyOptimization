#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <functional>

namespace HomeEnergy
{

	class Window
	{
	public:
		Window();

		void Init();

		void Update();
		void Render();
		void Close();

		void OnImGuiRender();

		GLFWwindow* GetWindow() { return m_Window; }

		uint32_t GetWidth() { return m_Props.Width; }
		uint32_t GetHeight() { return m_Props.Height; }

	private:
		GLFWwindow* m_Window = nullptr;
		struct WindowProps
		{
			std::string Title;
			uint32_t Width, Height;
			uint32_t PositionX, PositionY;
			bool VSync;
		};
		WindowProps m_Props;
	};
}
