#include "Input.h"

#include "Application.h"
#include "Window.h"
#include "GLFW/glfw3.h"

#include <unordered_map>
#include <string>
#include <algorithm>
#include <cmath>

namespace HomeEnergy
{
	bool Input::IsKeyDown(KeyCode key)
	{
		auto* window = static_cast<GLFWwindow*>(Application::Get().GetWindow()->GetWindow());
		auto state = glfwGetKey(window, static_cast<int32_t>(key));
		return state == GLFW_PRESS;
	}

	bool Input::IsKeyPressed(KeyCode key)
	{
		auto* window = static_cast<GLFWwindow*>(Application::Get().GetWindow()->GetWindow());
		static bool pressed = false;
		bool just_pressed = false;
		int state = glfwGetKey(window, static_cast<int32_t>(key));

		if (state == GLFW_PRESS)
		{
			if (!pressed)
			{
				just_pressed = true;
			}
			pressed = true;
		}
		else
		{
			pressed = false;
			just_pressed = false;
		}

		return just_pressed;
	}

	bool Input::IsMouseButtonDown(MouseCode button)
	{
		auto* window = static_cast<GLFWwindow*>(Application::Get().GetWindow()->GetWindow());
		auto state = glfwGetMouseButton(window, static_cast<int32_t>(button));
		return state == GLFW_PRESS;
	}

	bool Input::IsMouseButtonPressed(MouseCode button)
	{
		auto window = static_cast<GLFWwindow*>(Application::Get().GetWindow()->GetWindow());

		static bool pressed = false;
		static double last_click_time = 0;
		bool just_pressed = false;
		double current_time = glfwGetTime();
		int state = glfwGetMouseButton(window, static_cast<int>(button));

		if (state == GLFW_PRESS)
		{
			if (!pressed && (current_time - last_click_time) > 0.00001)
			{
				just_pressed = true;
			}
			pressed = true;
		}
		else
		{
			if (pressed)
			{
				last_click_time = current_time;
			}
			pressed = false;
			just_pressed = false;
		}

		return just_pressed;
	}
}