#pragma once
#include "Engine/Core/Core.h"

#include <glm/glm.hpp>

namespace HomeEnergy
{
	class Mesh;
	class Shader;
	class RendererAPI
	{
	public:
		RendererAPI();
		~RendererAPI();

		void BeginRendering();
		void EndRendering();

		void OnImGuiRender();

	private:

	};
}

