#pragma once
#include "Engine/Core/Core.h"
#include <glad/glad.h>

#include <glm/glm.hpp>

#include <vector>

namespace HomeEnergy
{
	struct GraphVertex
	{
		glm::vec2 Position;
		glm::vec3 Color;
	};

	struct TextVertex
	{
		glm::vec3 Position;
		glm::vec2 TexCoord;
		int ElementID = -1;
	};

	class Mesh;
	class Shader;
	class UIElement;
	class Font;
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

		void BuildThickLineMesh(const std::vector<glm::vec2>& points, float thickness, std::vector<GraphVertex>& outVertices, const glm::vec3& color, int roundSegments = 12);

		Ref<Shader> m_UIShader;
		Ref<Shader> m_TextShader;
		Ref<Shader> m_GraphShader;

		Ref<Font> m_Font;
		Ref<Font> m_BoldFont;

		GLuint m_GraphVAO, m_GraphVBO;

		std::vector<TextVertex> m_TextVertices;
		GLuint m_TextVAO, m_TextVBO, m_TextEBO;

	};
}

