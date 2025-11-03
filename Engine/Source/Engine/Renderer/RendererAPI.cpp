#include "RendererAPI.h"
#include <glad/glad.h>

#include "HomeEnergy.h"

#include "Mesh.h"
#include "Shader.h"
#include <imgui.h>

#include "Engine/UI/UIElement.h"
#include "Engine/UI/Elements/UIImage.h"
#include "Engine/UI/Elements/UILabel.h"
#include "Framebuffer.h"
#include "Shader.h"
#include "Texture.h"
#include "Mesh.h"
#include "Font.h"

namespace HomeEnergy
{
	void APIENTRY OpenGLMessageCallback(
		unsigned source,
		unsigned type,
		unsigned id,
		unsigned severity,
		int length,
		const char* message,
		const void* userParam)
	{
		switch (severity)
		{
			case GL_DEBUG_SEVERITY_HIGH:         Debug::Log(LogType::Error, message); return;
			case GL_DEBUG_SEVERITY_MEDIUM:       Debug::Log(LogType::Error, message); return;
			//case GL_DEBUG_SEVERITY_LOW:          Debug::Log(LogType::Warning, message); return;
			//case GL_DEBUG_SEVERITY_NOTIFICATION: Debug::Log(LogType::Info, message); return;
		}
	}

	RendererAPI::RendererAPI()
	{
		Debug::Log(LogType::Info, "Initializing OpenGL");

#ifdef ENERGY_DEBUG
		glEnable(GL_DEBUG_OUTPUT);
		glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
		glDebugMessageCallback(OpenGLMessageCallback, nullptr);

		glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, NULL, GL_TRUE);
#endif

		// OpenGL state
		// ------------
		glEnable(GL_CULL_FACE);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LESS);

		m_UIShader = CreateRef<Shader>("Resources/Shaders/basic.vert", "Resources/Shaders/basic.frag");
		m_TextShader = CreateRef<Shader>("Resources/Shaders/text.vert", "Resources/Shaders/text.frag");
	}

	RendererAPI::~RendererAPI()
	{

	}

	void RendererAPI::BeginRendering()
	{

	}

	void RendererAPI::EndRendering()
	{

	}

	void RendererAPI::OnImGuiRender()
	{

	}

	void RendererAPI::RenderUIElement(UIElement* element)
	{
		glm::mat4 projection = glm::ortho(0.0f, (float)Application::Get().GetFramebuffer()->GetSpecification().Width, 0.0f, (float)Application::Get().GetFramebuffer()->GetSpecification().Height, -2.0f, 2.0f);

		switch (element->GetType())
		{
			case ElementType::Image:
			{
				UIImage* uiImage = dynamic_cast<UIImage*>(element);

				m_UIShader->Use();
				m_UIShader->SetUniformMat4x4("uProjection", projection);
				glm::mat4 trans = glm::mat4(1.0f);
				trans = glm::translate(glm::mat4(1.0f), glm::vec3(element->GetPosition().x, element->GetPosition().y, element->GetZIndex())) * glm::scale(glm::mat4(1.0f), glm::vec3(element->GetSize().x, element->GetSize().y, 1.0f));

				m_UIShader->SetUniformMat4x4("uTransform", trans);
				uiImage->GetImage()->Bind(0);
				m_UIShader->SetUniformVector4("uColor", uiImage->GetColor());
				m_UIShader->SetUniformInt("uTexture", 0);
				uiImage->GetMesh()->Render(element->GetElementIndex());

				break;
			}
			case ElementType::Text:
			{
				UILabel* uiLabel = dynamic_cast<UILabel*>(element);

				m_TextShader->Use();
				m_TextShader->SetUniformMat4x4("uProjection", projection);

				// activate corresponding render state	
				m_TextShader->SetUniformVector3("textColor", uiLabel->GetColor());

				glm::mat4 trans = glm::mat4(1.0f);
				trans = glm::translate(glm::mat4(1.0f), glm::vec3(element->GetPosition().x, element->GetPosition().y, element->GetZIndex())) * glm::scale(glm::mat4(1.0f), glm::vec3(element->GetSize().x, element->GetSize().y, 1.0f));
				m_TextShader->SetUniformMat4x4("uTransform", trans);
				m_TextShader->SetUniformFloat("uZIndex", element->GetZIndex());
				m_TextShader->SetUniformInt("uElementIndex", element->GetElementIndex());

				glActiveTexture(GL_TEXTURE0);
				glBindVertexArray(uiLabel->GetFont()->GetVAO());

				float textWidth = 0.0f;
				float textHeight = 0.0f;
				glm::vec2 scale = glm::vec2(0.001f) * element->GetSize();

				for (auto c : uiLabel->GetText())
				{
					Character ch = uiLabel->GetFont()->GetCharacters()[c];
					textWidth += (ch.Advance >> 6) * scale.x;
					textHeight = std::max(textHeight, ch.Size.y * scale.y);
				}

				float startX = element->GetPosition().x - textWidth / 2.0f;
				float startY = element->GetPosition().y - textHeight / 2.0f;

				float x = startX;
				float y = 0.0f;

				// iterate through all characters
				std::string::const_iterator c;
				for (c = uiLabel->GetText().begin(); c != uiLabel->GetText().end(); c++)
				{
					Character ch = uiLabel->GetFont()->GetCharacters()[*c];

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
					glBindBuffer(GL_ARRAY_BUFFER, uiLabel->GetFont()->GetVBO());
					glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices); // be sure to use glBufferSubData and not glBufferData

					glBindBuffer(GL_ARRAY_BUFFER, 0);
					// render quad
					glDrawArrays(GL_TRIANGLES, 0, 6);
					// now advance cursors for next glyph (note that advance is number of 1/64 pixels)
					x += (ch.Advance >> 6) * scale.x; // bitshift by 6 to get value in pixels (2^6 = 64 (divide amount of 1/64th pixels by 64 to get amount of pixels))
				}
				glBindVertexArray(0);
				glBindTexture(GL_TEXTURE_2D, 0);

				break;
			}
			default:
				break;
		}
	}
}