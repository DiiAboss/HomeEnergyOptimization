#pragma once
#include "HomeEnergy.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace HomeEnergy
{
	struct Vertex
	{
		glm::vec3 Position;
		glm::vec2 TexCoord;
		int ElementIndex = -1;
	};

	class Mesh
	{
	public:
		Mesh();
		~Mesh();

		void Render(int elementIndex);

		void AddVertex(Vertex vertex);
		void AddLine(Vertex vertexA, Vertex vertexB);
		void CreateQuad(glm::vec2 size = glm::vec2(1.0f, 1.0f));
		void CreateRoundedQuad(glm::vec2 size = glm::vec2(1.0f, 1.0f));
		void End();
		void Reset();

	private:
		void SetupMesh();

		unsigned int m_VAO, m_VBO, m_EBO;

		std::vector<Vertex> m_Vertices;
		std::vector<uint32_t> m_Indices;
	};
}
