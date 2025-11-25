#include "Mesh.h"
#include <glad/glad.h>

#include <GLFW/glfw3.h>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/hash.hpp>

namespace HomeEnergy
{
	Mesh::Mesh()
	{
	}

	Mesh::~Mesh()
	{
		glDeleteBuffers(1, &m_EBO);
		glDeleteBuffers(1, &m_VBO);

		glDeleteVertexArrays(1, &m_VAO);
	}

	void Mesh::Render(int elementIndex)
	{
		if (m_Vertices.size() == 0)
			return;

		for (size_t i = 0; i < m_Vertices.size(); i++)
		{
			m_Vertices[i].ElementIndex = elementIndex;
		}

		glDeleteBuffers(1, &m_EBO);
		glDeleteBuffers(1, &m_VBO);
		glDeleteVertexArrays(1, &m_VAO);

		SetupMesh();

		// draw mesh
		glBindVertexArray(m_VAO);
		glDrawElements(GL_TRIANGLES, m_Indices.size(), GL_UNSIGNED_INT, 0);
		glBindVertexArray(0);
	}

	void Mesh::AddVertex(Vertex vertex)
	{
		m_Vertices.push_back(vertex);
	}

	void Mesh::AddLine(Vertex vertexA, Vertex vertexB)
	{
		m_Vertices.push_back(vertexA);
		m_Vertices.push_back(vertexB);
	}

	void Mesh::CreateQuad(glm::vec2 size)
	{
		float halfW = size.x * 0.5f;
		float halfH = size.y * 0.5f;

		m_Vertices = {
			// pos                           // uv
			{{-halfW, -halfH, 0.0f}, {0.0f, 0.0f}, -1}, // bottom-left
			{{ halfW, -halfH, 0.0f}, {1.0f, 0.0f}, -1}, // bottom-right
			{{ halfW,  halfH, 0.0f}, {1.0f, 1.0f}, -1}, // top-right
			{{-halfW,  halfH, 0.0f}, {0.0f, 1.0f}, -1}, // top-left
		};

		m_Indices = { 0, 1, 2, 2, 3, 0 };

		SetupMesh();
	}

	void Mesh::CreateRoundedQuad(glm::vec2 size)
	{

	}

	void Mesh::End()
	{
		if (m_Vertices.empty())
			return;

		m_Indices.clear(); // Clear any existing indices

		for (size_t i = 0; i < m_Vertices.size(); ++i)
		{
			m_Indices.push_back(static_cast<uint32_t>(i));
		}

		SetupMesh();
	}

	void Mesh::Reset()
	{
		if (m_Vertices.empty())
			return;

		m_Vertices.clear();
		m_Indices.clear();
	}

	void Mesh::SetupMesh()
	{
		glGenVertexArrays(1, &m_VAO);
		glGenBuffers(1, &m_VBO);
		glGenBuffers(1, &m_EBO);

		glBindVertexArray(m_VAO);
		glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

		glBufferData(GL_ARRAY_BUFFER, m_Vertices.size() * sizeof(Vertex), &m_Vertices[0], GL_STATIC_DRAW);

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_Indices.size() * sizeof(unsigned int), &m_Indices[0], GL_STATIC_DRAW);

		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);

		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, TexCoord));

		glEnableVertexAttribArray(2);
		glVertexAttribIPointer(2, 1, GL_INT, sizeof(Vertex), (void*)offsetof(Vertex, ElementIndex));

		glBindVertexArray(0);
	}
}