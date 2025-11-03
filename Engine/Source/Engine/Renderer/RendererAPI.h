#pragma once
#include "Engine/Core/Core.h"

#include <glm/glm.hpp>

namespace HomeEnergy
{
	class Mesh;
	class Shader;
	class UIElement;
	class RendererAPI
	{
	public:
		RendererAPI();
		~RendererAPI();

		void BeginRendering();
		void EndRendering();

		void OnImGuiRender();

		void RenderUIElement(UIElement* element);

	private:
		Ref<Shader> m_UIShader;
		Ref<Shader> m_TextShader;
	};
}

