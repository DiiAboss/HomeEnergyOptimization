#pragma once
#include "HomeEnergy.h"
#include <glm/glm.hpp>
#include <glad/glad.h>

namespace HomeEnergy
{
	/// Holds all state information relevant to a character as loaded using FreeType
	struct Character
	{
		unsigned int TextureID; // ID handle of the glyph texture
		glm::ivec2   Size;      // Size of glyph
		glm::ivec2   Bearing;   // Offset from baseline to left/top of glyph
		unsigned int Advance;   // Horizontal offset to advance to next glyph
	};

	class Font
	{
	public:
		Font(std::filesystem::path path);

		std::map<GLchar, Character> GetCharacters() { return m_Characters; }

		unsigned int GetVAO() { return m_VAO; }
		unsigned int GetVBO() { return m_VBO; }

	private:
		std::map<GLchar, Character> m_Characters;
		unsigned int m_VAO, m_VBO; // TEMP
	};
}

