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
#include <Engine/UI/Elements/UIGraph.h>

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

		glDisable(GL_CULL_FACE);

		m_UIShader = CreateRef<Shader>("Resources/Shaders/basic.vert", "Resources/Shaders/basic.frag");
		m_TextShader = CreateRef<Shader>("Resources/Shaders/text.vert", "Resources/Shaders/text.frag");
		m_GraphShader = CreateRef<Shader>("Resources/Shaders/graph.vert", "Resources/Shaders/graph.frag");

		m_Font = CreateRef<Font>("Resources/Fonts/OpenSans/OpenSans-Regular.ttf");
		m_BoldFont = CreateRef<Font>("Resources/Fonts/OpenSans/OpenSans-Bold.ttf");

		glGenVertexArrays(1, &m_GraphVAO);
		glGenBuffers(1, &m_GraphVBO);

		glBindVertexArray(m_GraphVAO);
		glBindBuffer(GL_ARRAY_BUFFER, m_GraphVBO);
		glBufferData(GL_ARRAY_BUFFER, 0, nullptr, GL_DYNAMIC_DRAW); // initially empty

		// Layout: vec2 position + vec3 color
		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(GraphVertex), (void*)offsetof(GraphVertex, Position));

		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(GraphVertex), (void*)offsetof(GraphVertex, Color));

		glBindVertexArray(0);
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
		glm::mat4 projection = glm::ortho(0.0f, (float)Application::Get().GetFramebuffer()->GetSpecification().Width, 0.0f, (float)Application::Get().GetFramebuffer()->GetSpecification().Height, -10.0f, 10.0f);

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

				glm::mat4 trans = glm::mat4(1.0f);
				trans = glm::translate(glm::mat4(1.0f), glm::vec3(uiLabel->GetPosition().x, uiLabel->GetPosition().y, uiLabel->GetZIndex())) * glm::rotate(glm::mat4(1.0f), glm::radians(uiLabel->GetRotation()), glm::vec3(0.0, 0.0, 1.0)) * glm::scale(glm::mat4(1.0f), glm::vec3(uiLabel->GetSize().x, uiLabel->GetSize().y, 1.0f));
				
				Ref<Font> font = m_Font;
				if (uiLabel->GetIsBold())
					font = m_BoldFont;

				const auto& fontGeometry = font->GetMSDFData()->FontGeometry;

				double lineWidth = 0.0;
				for (size_t i = 0; i < uiLabel->GetText().size(); i++)
				{
					char c = uiLabel->GetText()[i];
					if (c == '\t')
						lineWidth += 4.0 * fontGeometry.getGlyph(' ')->getAdvance();
					else if (c == ' ')
						lineWidth += fontGeometry.getGlyph(' ')->getAdvance();
					else
					{
						auto glyph = fontGeometry.getGlyph(c);
						if (!glyph)
							glyph = fontGeometry.getGlyph('?');
						if (!glyph)
							continue;
						double advance = glyph->getAdvance();
						if (i < uiLabel->GetText().size() - 1)
							fontGeometry.getAdvance(advance, c, uiLabel->GetText()[i + 1]);
						lineWidth += advance;
					}
				}

				const auto& metrics = fontGeometry.getMetrics();
				Ref<Texture> fontAtlas = font->GetAtlasTexture();
				std::string text = uiLabel->GetText();

				float lineSpacing = 0.0f;
				float kerning = 0.0f;

				double fsScale = 0.1f / (metrics.ascenderY - metrics.descenderY);

				double x = 0.0f;
				float labelWidth = uiLabel->GetSize().x; // or some width property
				float normalizedWidth = (lineWidth - 0) / (10 - 0);
				switch (uiLabel->GetTextAlignment())
				{
					case TextAlignment::Left:
						x = 0.0f;
						break;

					case TextAlignment::Center:
						x = -normalizedWidth / 2.0; // centered around transform origin
						break;

					case TextAlignment::Right:
						x = -normalizedWidth;
						break;
				}

				double y = 0.0f;

				const float spaceGlyphAdvance = fontGeometry.getGlyph(' ')->getAdvance();

				for (size_t i = 0; i < text.size(); i++)
				{
					char character = text[i];
					if (character == '\r')
						continue;

					if (character == '\n')
					{
						x = 0.0f;
						y -= fsScale * metrics.lineHeight + lineSpacing;
						continue;
					}

					if (character == ' ')
					{
						float advance = spaceGlyphAdvance;
						if (i < text.size() - 1)
						{
							char nextCharacter = text[i + 1];
							double dAdvance;
							fontGeometry.getAdvance(dAdvance, character, nextCharacter);
							advance = (float)dAdvance;
						}

						x += fsScale * advance + lineSpacing;
					}

					if (character == '\t')
					{
						x += 4.0f * (fsScale * spaceGlyphAdvance + lineSpacing);
						continue;
					}

					auto glyph = fontGeometry.getGlyph(character);
					if (!glyph)
						glyph = fontGeometry.getGlyph('?');
					if (!glyph)
						return;

					double al, ab, ar, at;
					glyph->getQuadAtlasBounds(al, ab, ar, at);
					glm::vec2 texCoordMin((float)al, (float)ab);
					glm::vec2 texCoordMax((float)ar, (float)at);

					double pl, pb, pr, pt;
					glyph->getQuadPlaneBounds(pl, pb, pr, pt);
					glm::vec2 quadMin((float)pl, (float)pb);
					glm::vec2 quadMax((float)pr, (float)pt);

					quadMin *= fsScale, quadMax *= fsScale;
					quadMin += glm::vec2(x, y);
					quadMax += glm::vec2(x, y);

					float texelWidth = 1.0f / fontAtlas->GetWidth();
					float texelHeight = 1.0f / fontAtlas->GetHeight();
					texCoordMin *= glm::vec2(texelWidth, texelHeight);
					texCoordMax *= glm::vec2(texelWidth, texelHeight);

					// Create Quad Vertices

					std::vector<TextVertex> textVertices;
					textVertices.resize(4);

					int elementID = uiLabel->GetElementID();

					textVertices[0].Position = glm::vec4(quadMin, 0.0f, 1.0f);
					textVertices[0].TexCoord = texCoordMin;
					textVertices[0].ElementID = elementID;

					textVertices[1].Position = glm::vec4(quadMin.x, quadMax.y, 0.0f, 1.0f);
					textVertices[1].TexCoord = { texCoordMin.x, texCoordMax.y };
					textVertices[1].ElementID = elementID;

					textVertices[2].Position = glm::vec4(quadMax, 0.0f, 1.0f);
					textVertices[2].TexCoord = texCoordMax;
					textVertices[2].ElementID = elementID;

					textVertices[3].Position = glm::vec4(quadMax.x, quadMin.y, 0.0f, 1.0f);
					textVertices[3].TexCoord = { texCoordMax.x, texCoordMin.y };
					textVertices[3].ElementID = elementID;

					std::vector<uint32_t> textIndices = {
					0, 1, 2, 2, 3, 0,       // Front face
					};

					m_TextShader->Use();
					m_TextShader->SetUniformMat4x4("u_Projection", projection);
					m_TextShader->SetUniformMat4x4("u_Transform", trans);
					fontAtlas->Bind(0);
					m_TextShader->SetUniformInt("u_Font", 0);
					m_TextShader->SetUniformVector4("u_Color", glm::vec4(uiLabel->GetColor().x, uiLabel->GetColor().y, uiLabel->GetColor().z, 1.0f));
					m_TextShader->SetUniformFloat("u_PxRange", 4.0f);
					m_TextShader->SetUniformFloat("u_FontScale", 1.0f);

					//bool isBold = false;
					//bool isItalic = false;

					//if (isBold)
					//	m_TextShader->SetUniformFloat("u_BoldOffset", 0.2f);
					//else
					//	m_TextShader->SetUniformFloat("u_BoldOffset", 0.0f);

					//if (isItalic)
					//	m_TextShader->SetUniformFloat("u_ShearFactor", 0.2f);
					//else
					//	m_TextShader->SetUniformFloat("u_ShearFactor", 0.0f);

					// Create VBO and Render Quad

					// TODO(Jeff): Create this once, perhaps a Text Mesh class
					unsigned int vao, vbo, ebo;
					glGenVertexArrays(1, &vao);
					glGenBuffers(1, &vbo);
					glGenBuffers(1, &ebo);

					glBindVertexArray(vao);
					glBindBuffer(GL_ARRAY_BUFFER, vbo);

					glBufferData(GL_ARRAY_BUFFER, textVertices.size() * sizeof(TextVertex), &textVertices[0], GL_STATIC_DRAW);

					glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
					glBufferData(GL_ELEMENT_ARRAY_BUFFER, textIndices.size() * sizeof(unsigned int), &textIndices[0], GL_STATIC_DRAW);

					glEnableVertexAttribArray(0);
					glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(TextVertex), (void*)0);

					glEnableVertexAttribArray(1);
					glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(TextVertex), (void*)offsetof(TextVertex, TexCoord));

					glEnableVertexAttribArray(2);
					glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, sizeof(TextVertex), (void*)offsetof(TextVertex, ElementID));

					glBindVertexArray(0);

					// Draw Text
					glBindVertexArray(vao);
					glDrawElements(GL_TRIANGLES, textIndices.size(), GL_UNSIGNED_INT, 0);
					glBindVertexArray(0);

					glDeleteBuffers(1, &ebo);
					glDeleteBuffers(1, &vbo);
					glDeleteVertexArrays(1, &vao);

					if (i < text.size() - 1)
					{
						double advance = glyph->getAdvance();
						char nextCharacter = text[i + 1];
						fontGeometry.getAdvance(advance, character, nextCharacter);

						x += fsScale * advance + kerning;
					}
				}
				
				break;
			}
			case ElementType::Graph:
			{
				UIGraph* uiGraph = dynamic_cast<UIGraph*>(element);
				m_GraphShader->Use();

				switch (uiGraph->GetGraphData().Type)
				{
					case GraphType::Line:
					{
						std::vector<GraphVertex> vertices;
						glm::vec3 color = { 0.2f, 0.7f, 1.0f };

						std::vector<glm::vec2> normalizedPoints;
						normalizedPoints.reserve(uiGraph->GetGraphData().LineData.Points.size());

						for (const glm::vec2& p : uiGraph->GetGraphData().LineData.Points)
						{
							float x = (p.x - uiGraph->GetGraphData().Range.MinX) / (uiGraph->GetGraphData().Range.MaxX - uiGraph->GetGraphData().Range.MinX) + 0.37f;
							float y = (p.y - uiGraph->GetGraphData().Range.MinY) / (uiGraph->GetGraphData().Range.MaxY - uiGraph->GetGraphData().Range.MinY) + 0.5f;

							// Map from [0,1] → [-1,+1] (NDC-style)
							glm::vec2 graphPos = glm::vec2(x * 2.0f - 1.0f, y * 2.0f - 1.0f) * 0.5f;
							normalizedPoints.push_back(graphPos);
						}

						BuildThickLineMesh(normalizedPoints, 0.05f, vertices, color);

						m_GraphShader->SetUniformMat4x4("uProjection", projection);

						glm::mat4 trans = glm::mat4(1.0f);
						trans = glm::translate(glm::mat4(1.0f), glm::vec3(element->GetPosition().x, element->GetPosition().y, element->GetZIndex())) * glm::scale(glm::mat4(1.0f), glm::vec3(element->GetSize().x, element->GetSize().y, 1.0f));

						m_GraphShader->SetUniformMat4x4("uTransform", trans);

						glBindVertexArray(m_GraphVAO);
						glBindBuffer(GL_ARRAY_BUFFER, m_GraphVBO);
						glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(GraphVertex), vertices.data(), GL_DYNAMIC_DRAW);

						glDrawArrays(GL_TRIANGLES, 0, (GLsizei)vertices.size());

						glBindVertexArray(0);
						glUseProgram(0);

						break;
					}
					case GraphType::Bar:
					{
						std::vector<GraphVertex> vertices;

						float numBars = (float)uiGraph->GetGraphData().BarData.Data.size();
						float barWidth = 1.0f / numBars;      // normalized per bar
						float barGap = barWidth * 0.25f;    // gap between bars

						float totalGraphWidth = numBars * barWidth; // or include gaps if you want
						float xOffset = (1.0f - totalGraphWidth) / 2.0f; // offset to center

						for (size_t i = 0; i < numBars; ++i)
						{
							float value = uiGraph->GetGraphData().BarData.Data[i];

							float x0 = xOffset + i * barWidth;
							float x1 = x0 + barWidth * 0.75f; // small gap

							// Y range
							float y0 = 0.0f;
							float y1 = (value - uiGraph->GetGraphData().Range.MinY) /
								(uiGraph->GetGraphData().Range.MaxY - uiGraph->GetGraphData().Range.MinY);

							glm::vec3 color = { 0.3f, 0.6f, 1.0f };

							vertices.push_back({ {x0, y0}, color });
							vertices.push_back({ {x1, y0}, color });
							vertices.push_back({ {x0, y1}, color });

							vertices.push_back({ {x1, y0}, color });
							vertices.push_back({ {x1, y1}, color });
							vertices.push_back({ {x0, y1}, color });
						}

						m_GraphShader->SetUniformMat4x4("uProjection", projection);

						glm::mat4 trans = glm::mat4(1.0f);
						trans = glm::translate(glm::mat4(1.0f), glm::vec3(element->GetPosition().x, element->GetPosition().y, element->GetZIndex())) * glm::scale(glm::mat4(1.0f), glm::vec3(element->GetSize().x, element->GetSize().y, 1.0f));

						m_GraphShader->SetUniformMat4x4("uTransform", trans);

						glBindVertexArray(m_GraphVAO);
						glBindBuffer(GL_ARRAY_BUFFER, m_GraphVBO);
						glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(GraphVertex), vertices.data(), GL_DYNAMIC_DRAW);

						glDrawArrays(GL_TRIANGLES, 0, (GLsizei)vertices.size());

						glBindVertexArray(0);
						glUseProgram(0);
						break;
					}
					case GraphType::Pie:
					{
						std::vector<float> values;
						float total = 0.0f;

						for (auto& s : uiGraph->GetGraphData().PieData.Sections)
						{
							float v = s.Data;
							values.push_back(v);
							total += v;
						}

						std::vector<GraphVertex> vertices;
						glm::vec2 center(0.25f, 0.25f);
						float radius = 0.75f;
						float angleStart = 0.0f;

						for (size_t i = 0; i < values.size(); ++i)
						{
							float value = values[i];
							float angleEnd = angleStart + (value / total) * 2.0f * glm::pi<float>();
							glm::vec3 color = uiGraph->GetGraphData().PieData.Sections[i].Color;

							int segments = 50;
							for (int s = 0; s < segments; ++s)
							{
								float a0 = glm::mix(angleStart, angleEnd, s / (float)segments);
								float a1 = glm::mix(angleStart, angleEnd, (s + 1) / (float)segments);

								glm::vec2 p1 = center + radius * glm::vec2(cos(a0), sin(a0));
								glm::vec2 p2 = center + radius * glm::vec2(cos(a1), sin(a1));

								vertices.push_back({ center, color });
								vertices.push_back({ p1, color });
								vertices.push_back({ p2, color });
							}

							angleStart = angleEnd;
						}


						m_GraphShader->SetUniformMat4x4("uProjection", projection);

						glm::mat4 trans = glm::mat4(1.0f);
						trans = glm::translate(glm::mat4(1.0f), glm::vec3(element->GetPosition().x, element->GetPosition().y, element->GetZIndex())) * glm::scale(glm::mat4(1.0f), glm::vec3(element->GetSize().x, element->GetSize().y, 1.0f));

						m_GraphShader->SetUniformMat4x4("uTransform", trans);

						glBindVertexArray(m_GraphVAO);
						glBindBuffer(GL_ARRAY_BUFFER, m_GraphVBO);
						glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(GraphVertex), vertices.data(), GL_DYNAMIC_DRAW);

						glDrawArrays(GL_TRIANGLES, 0, (GLsizei)vertices.size());

						glBindVertexArray(0);
						glUseProgram(0);
						break;
					}
					default:
						break;
				}

				break;
			}
			default:
				break;
		}
	}

	static bool LineIntersection(const glm::vec2& p1, const glm::vec2& p2,
		const glm::vec2& p3, const glm::vec2& p4,
		glm::vec2& out)
	{
		glm::vec2 s1 = p2 - p1;
		glm::vec2 s2 = p4 - p3;
		float denom = (-s2.x * s1.y + s1.x * s2.y);
		if (fabs(denom) < 1e-6f)
			return false;

		float s = (-s1.y * (p1.x - p3.x) + s1.x * (p1.y - p3.y)) / denom;
		out = p3 + (s2 * s);
		return true;
	}

	void RendererAPI::BuildThickLineMesh(const std::vector<glm::vec2>& points, float thickness, std::vector<GraphVertex>& outVertices, const glm::vec3& color, int roundSegments)
	{
		outVertices.clear();
		if (points.size() < 2)
			return;

		float half = thickness * 0.5f;
		size_t n = points.size();

		std::vector<glm::vec2> left(n);
		std::vector<glm::vec2> right(n);

		// Compute offset edges
		for (size_t i = 0; i < n - 1; ++i)
		{
			glm::vec2 dir = glm::normalize(points[i + 1] - points[i]);
			glm::vec2 normal(-dir.y, dir.x);

			glm::vec2 l0 = points[i] + normal * half;
			glm::vec2 r0 = points[i] - normal * half;
			glm::vec2 l1 = points[i + 1] + normal * half;
			glm::vec2 r1 = points[i + 1] - normal * half;

			if (i == 0)
			{
				left[i] = l0;
				right[i] = r0;
			}

			if (i + 1 == n - 1)
			{
				left[i + 1] = l1;
				right[i + 1] = r1;
			}

			// Compute intersections for joints
			if (i + 1 < n - 1)
			{
				glm::vec2 nextDir = glm::normalize(points[i + 2] - points[i + 1]);
				glm::vec2 nextNormal(-nextDir.y, nextDir.x);

				glm::vec2 lNext0 = points[i + 1] + nextNormal * half;
				glm::vec2 rNext0 = points[i + 1] - nextNormal * half;

				glm::vec2 lIntersect, rIntersect;
				bool lHit = LineIntersection(l0, l1, lNext0, lNext0 + nextDir * 10.0f, lIntersect);
				bool rHit = LineIntersection(r0, r1, rNext0, rNext0 + nextDir * 10.0f, rIntersect);

				left[i + 1] = lHit ? lIntersect : l1;
				right[i + 1] = rHit ? rIntersect : r1;
			}
		}

		// Build triangles
		for (size_t i = 0; i < n - 1; ++i)
		{
			glm::vec2 l0 = left[i];
			glm::vec2 r0 = right[i];
			glm::vec2 l1 = left[i + 1];
			glm::vec2 r1 = right[i + 1];

			outVertices.push_back({ l0, color });
			outVertices.push_back({ r0, color });
			outVertices.push_back({ l1, color });

			outVertices.push_back({ l1, color });
			outVertices.push_back({ r0, color });
			outVertices.push_back({ r1, color });
		}
	}
}