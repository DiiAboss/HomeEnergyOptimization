#include "UILabel.h"

#include "Engine/Renderer/Font.h"
#include "Engine/Renderer/Shader.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <cmath>

namespace HomeEnergy
{
	UILabel::UILabel(glm::vec2 position, glm::vec2 size)
	{
		m_Font = CreateRef<Font>("Resources/Fonts/Arial/arial.ttf");
        m_Type = ElementType::Text;
        m_Text = "Test";
        m_LocalPosition = position;
        m_WorldPosition = position;
        m_LocalSize = size;
        m_WorldSize = size;
        m_ElementID = UUID();
	}

    UILabel::UILabel(glm::vec2 position, glm::vec2 size, UUID elementID)
    {
        m_Font = CreateRef<Font>("Resources/Fonts/Arial/arial.ttf");
        m_Type = ElementType::Text;
        m_Text = "Test";
        m_LocalPosition = position;
        m_WorldPosition = position;
        m_LocalSize = size;
        m_WorldSize = size;
        m_ElementID = elementID;
    }

	UILabel::UILabel(glm::vec2 position, glm::vec2 size, std::string text)
	{
		m_Text = text;
		m_Font = CreateRef<Font>("Resources/Fonts/Arial/arial.ttf");
        m_Type = ElementType::Text;
        m_LocalPosition = position;
        m_WorldPosition = position;
        m_LocalSize = size;
        m_WorldSize = size;
        m_ElementID = UUID();
	}

    UILabel::~UILabel()
    {
        m_Font.reset();
        m_Text = "";
    }

	void UILabel::Update(float deltaTime)
	{
        UIElement::Update(deltaTime);
	}

	void UILabel::Render(Ref<Shader> shader)
	{
        // activate corresponding render state	
        shader->SetUniformVector3("textColor", m_Color);

        glm::mat4 trans = glm::mat4(1.0f);
        trans = glm::translate(glm::mat4(1.0f), glm::vec3(m_WorldPosition.x, m_WorldPosition.y, m_ZIndex)) * glm::scale(glm::mat4(1.0f), glm::vec3(m_WorldSize.x, m_WorldSize.y, 1.0f));
        shader->SetUniformMat4x4("uTransform", trans);
        shader->SetUniformFloat("uZIndex", m_ZIndex);
        shader->SetUniformInt("uElementIndex", m_ElementIndex);

        glActiveTexture(GL_TEXTURE0);
        glBindVertexArray(m_Font->GetVAO());

        float textWidth = 0.0f;
        float textHeight = 0.0f;
        glm::vec2 scale = glm::vec2(0.001f) * m_WorldSize;

        for (auto c : m_Text)
        {
            Character ch = m_Font->GetCharacters()[c];
            textWidth += (ch.Advance >> 6) * scale.x;
            textHeight = std::max(textHeight, ch.Size.y * scale.y);
        }

        float startX = m_WorldPosition.x - textWidth / 2.0f;
        float startY = m_WorldPosition.y - textHeight / 2.0f;

        float x = startX;
        float y = 0.0f;

        // iterate through all characters
        std::string::const_iterator c;
        for (c = m_Text.begin(); c != m_Text.end(); c++)
        {
            Character ch = m_Font->GetCharacters()[*c];

            float xpos = x + ch.Bearing.x * scale.x;
            float ypos = startY - (ch.Size.y - ch.Bearing.y) * scale.y;

            float w = ch.Size.x * scale.x;
            float h = ch.Size.y * scale.y;
            // update VBO for each character
            float vertices[6][4] = {
                { xpos,     ypos + h,   0.0f, 0.0f },
                { xpos,     ypos,       0.0f, 1.0f },
                { xpos + w, ypos,       1.0f, 1.0f },

                { xpos,     ypos + h,   0.0f, 0.0f },
                { xpos + w, ypos,       1.0f, 1.0f },
                { xpos + w, ypos + h,   1.0f, 0.0f }
            };
            // render glyph texture over quad
            glBindTexture(GL_TEXTURE_2D, ch.TextureID);
            // update content of VBO memory
            glBindBuffer(GL_ARRAY_BUFFER, m_Font->GetVBO());
            glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices); // be sure to use glBufferSubData and not glBufferData

            glBindBuffer(GL_ARRAY_BUFFER, 0);
            // render quad
            glDrawArrays(GL_TRIANGLES, 0, 6);
            // now advance cursors for next glyph (note that advance is number of 1/64 pixels)
            x += (ch.Advance >> 6) * scale.x; // bitshift by 6 to get value in pixels (2^6 = 64 (divide amount of 1/64th pixels by 64 to get amount of pixels))
        }
        glBindVertexArray(0);
        glBindTexture(GL_TEXTURE_2D, 0);
	}
}