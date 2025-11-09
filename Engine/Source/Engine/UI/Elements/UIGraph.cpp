#include "UIGraph.h"
#include "UIImage.h"
#include "UILabel.h"

namespace HomeEnergy
{
	UIGraph::UIGraph(glm::vec2 position, glm::vec2 size)
	{
		m_Type = ElementType::Graph;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_LocalSize = size;
		m_WorldSize = size;
		m_ElementID = UUID();
	}

	UIGraph::UIGraph(glm::vec2 position, glm::vec2 size, UUID elementID)
	{
		m_Type = ElementType::Graph;
		m_LocalPosition = position;
		m_WorldPosition = position;
		m_LocalSize = size;
		m_WorldSize = size;
		m_ElementID = elementID;
	}

	UIGraph::~UIGraph()
	{

	}

	void UIGraph::Update(float deltaTime)
	{
		// Position elements
		{
			glm::vec2 elementPos = m_GraphBG->GetLocalPosition();
			elementPos.x = elementPos.x + m_WorldPosition.x;
			elementPos.y = elementPos.y + m_WorldPosition.y;
			m_GraphBG->SetPosition(elementPos);
		}

		{
			glm::vec2 elementPos = m_GraphTitle->GetLocalPosition();
			elementPos.x = elementPos.x + m_WorldPosition.x;
			elementPos.y = elementPos.y + m_WorldPosition.y;
			m_GraphTitle->SetPosition(elementPos);
		}

		switch (m_GraphData.Type)
		{
			case GraphType::Line:
			{
				for (auto& label : m_XAxisLabels)
				{
					glm::vec2 elementPos = label->GetLocalPosition();
					elementPos.x = elementPos.x + m_WorldPosition.x;
					elementPos.y = elementPos.y + m_WorldPosition.y;
					label->SetPosition(elementPos);
				}

				for (auto& label : m_YAxisLabels)
				{
					glm::vec2 elementPos = label->GetLocalPosition();
					elementPos.x = elementPos.x + m_WorldPosition.x;
					elementPos.y = elementPos.y + m_WorldPosition.y;
					label->SetPosition(elementPos);
				}

				{
					glm::vec2 elementPos = m_XAxisTitle->GetLocalPosition();
					elementPos.x = elementPos.x + m_WorldPosition.x;
					elementPos.y = elementPos.y + m_WorldPosition.y;
					m_XAxisTitle->SetPosition(elementPos);
				}

				{
					glm::vec2 elementPos = m_YAxisTitle->GetLocalPosition();
					elementPos.x = elementPos.x + m_WorldPosition.x;
					elementPos.y = elementPos.y + m_WorldPosition.y;
					m_YAxisTitle->SetPosition(elementPos);
				}
				break;
			}
			case GraphType::Bar:
			{
				for (auto& label : m_XAxisLabels)
				{
					glm::vec2 elementPos = label->GetLocalPosition();
					elementPos.x = elementPos.x + m_WorldPosition.x;
					elementPos.y = elementPos.y + m_WorldPosition.y;
					label->SetPosition(elementPos);
				}

				for (auto& label : m_YAxisLabels)
				{
					glm::vec2 elementPos = label->GetLocalPosition();
					elementPos.x = elementPos.x + m_WorldPosition.x;
					elementPos.y = elementPos.y + m_WorldPosition.y;
					label->SetPosition(elementPos);
				}

				{
					glm::vec2 elementPos = m_XAxisTitle->GetLocalPosition();
					elementPos.x = elementPos.x + m_WorldPosition.x;
					elementPos.y = elementPos.y + m_WorldPosition.y;
					m_XAxisTitle->SetPosition(elementPos);
				}

				{
					glm::vec2 elementPos = m_YAxisTitle->GetLocalPosition();
					elementPos.x = elementPos.x + m_WorldPosition.x;
					elementPos.y = elementPos.y + m_WorldPosition.y;
					m_YAxisTitle->SetPosition(elementPos);
				}
				break;
			}
			case GraphType::Pie:
			{
				{
					glm::vec2 elementPos = m_LegendLabel->GetLocalPosition();
					elementPos.x = elementPos.x + m_WorldPosition.x;
					elementPos.y = elementPos.y + m_WorldPosition.y;
					m_LegendLabel->SetPosition(elementPos);
				}

				for (auto& label : m_LegendData)
				{
					glm::vec2 elementPos = label->GetLocalPosition();
					elementPos.x = elementPos.x + m_WorldPosition.x;
					elementPos.y = elementPos.y + m_WorldPosition.y;
					label->SetPosition(elementPos);
				}

				for (auto& image : m_LegendColors)
				{
					glm::vec2 elementPos = image->GetLocalPosition();
					elementPos.x = elementPos.x + m_WorldPosition.x;
					elementPos.y = elementPos.y + m_WorldPosition.y;
					image->SetPosition(elementPos);
				}

				break;
			}
			default:
				break;
		}
	}

	void UIGraph::Render()
	{
		if (!m_IsHidden)
		{
			Application::Get().GetRendererAPI()->RenderUIElement(this);
			m_GraphBG->Render();
			m_GraphTitle->Render();

			switch (m_GraphData.Type)
			{
				case GraphType::Line:
				{
					for (auto& label : m_XAxisLabels)
					{
						label->Render();
					}

					for (auto& label : m_YAxisLabels)
					{
						label->Render();
					}

					m_XAxisTitle->Render();
					m_YAxisTitle->Render();
					break;
				}
				case GraphType::Bar:
				{
					for (auto& label : m_XAxisLabels)
					{
						label->Render();
					}

					for (auto& label : m_YAxisLabels)
					{
						label->Render();
					}

					m_XAxisTitle->Render();
					m_YAxisTitle->Render();
					break;
				}
				case GraphType::Pie:
				{
					m_LegendLabel->Render();

					for (auto& label : m_LegendData)
					{
						label->Render();
					}

					for (auto& image : m_LegendColors)
					{
						image->Render();
					}

					break;
				}
				default:
					break;
			}	
		}
	}

	void UIGraph::InitializeGraph(Ref<UIManager> manager, int& elementCount, GraphData data)
	{
		m_GraphData = data;

		SetElementIndex(elementCount);
		elementCount++;

		switch (m_GraphData.Type)
		{
			case GraphType::Line:
			{
				m_GraphBG = CreateRef<UIImage>(glm::vec2(100.0f, 125.0f), glm::vec2(m_WorldSize.x * 25.0f, m_WorldSize.y * 25.0f));
				break;
			}
			case GraphType::Bar:
			{
				m_GraphBG = CreateRef<UIImage>(glm::vec2(100.0f, 125.0f), glm::vec2(m_WorldSize.x * 25.0f, m_WorldSize.y * 25.0f));
				break;
			}
			case GraphType::Pie:
			{
				m_GraphBG = CreateRef<UIImage>(glm::vec2(75.0f, 125.0f), glm::vec2(m_WorldSize.x * 40.0f, m_WorldSize.y * 25.0f));
				break;
			}
			default:
				break;
		}
		
		m_GraphBG->SetImage("Resources/Textures/White.png");
		m_GraphBG->SetElementIndex(elementCount);
		elementCount++;

		m_GraphTitle = CreateRef<UILabel>(glm::vec2(150.0f, 350.0f), m_WorldSize * 3.0f);
		m_GraphTitle->SetText(data.Title);
		m_GraphTitle->SetElementIndex(elementCount);
		m_GraphTitle->SetZIndex(0.5f);
		m_GraphTitle->SetTextAlignment(TextAlignment::Center);
		m_GraphTitle->SetColor(glm::vec3(0.0f));
		elementCount++;

		// Create XAxis Labels
		switch (data.Type)
		{
			case GraphType::Line:
			{
				m_XAxisTitle = CreateRef<UILabel>(glm::vec2(150.0f, -100.0f), m_WorldSize * 2.0f);
				m_XAxisTitle->SetText(data.XAxisLabel);
				m_XAxisTitle->SetElementIndex(elementCount);
				m_XAxisTitle->SetZIndex(0.5f);
				m_XAxisTitle->SetTextAlignment(TextAlignment::Center);
				m_XAxisTitle->SetColor(glm::vec3(0.0f));
				elementCount++;

				m_YAxisTitle = CreateRef<UILabel>(glm::vec2(-100.0f, 0.0f), m_WorldSize * 2.0f);
				m_YAxisTitle->SetText(data.YAxisLabel);
				m_YAxisTitle->SetElementIndex(elementCount);
				m_YAxisTitle->SetZIndex(0.5f);
				m_YAxisTitle->SetColor(glm::vec3(0.0f));
				m_YAxisTitle->SetTextAlignment(TextAlignment::Left);
				m_YAxisTitle->SetRotation(90.f);
				elementCount++;

				glm::vec2 graphMin = { 0.0f, 0.0f };                   // bottom-left in local element space
				glm::vec2 graphMax = { m_WorldSize.x, m_WorldSize.y }; // top-right
				float numBars = (float)data.LineData.Points.size();
				float barWidth = (graphMax.x - graphMin.x) / numBars;
				float graphHeight = graphMax.y - graphMin.y;

				for (int i = 0; i < data.LineData.XAxis.size(); i++)
				{
					// Center label on the bar
					float x = graphMin.x + i * barWidth + barWidth * 0.5f;
					float y = graphMin.y - 20.0f; // offset below the graph

					Ref<UILabel> xAxisLabel = CreateRef<UILabel>(glm::vec2(x, y), m_WorldSize);
					xAxisLabel->SetText(data.LineData.XAxis[i]);
					xAxisLabel->SetElementIndex(elementCount);
					xAxisLabel->SetZIndex(0.5f);
					xAxisLabel->SetColor(glm::vec3(0.0f));
					//xAxisLabel->SetRotation(45.0f);
					xAxisLabel->SetTextAlignment(TextAlignment::Center);
					elementCount++;
					m_XAxisLabels.push_back(xAxisLabel);
				}

				float minY = data.Range.MinY;
				float maxY = data.Range.MaxY;

				for (int i = 0; i < data.LineData.YAxis.size(); i++)
				{
					// Compute normalized value
					float value = std::stof(data.LineData.YAxis[i]); // convert label string to number if needed
					float yNorm = (value - minY) / (maxY - minY);
					float y = graphMin.y + yNorm * graphHeight;
					float x = graphMin.x - 30.0f; // offset left of the graph

					Ref<UILabel> yAxisLabel = CreateRef<UILabel>(glm::vec2(x, y), m_WorldSize);
					yAxisLabel->SetText(data.LineData.YAxis[i]);
					yAxisLabel->SetElementIndex(elementCount);
					yAxisLabel->SetZIndex(0.5f);
					yAxisLabel->SetColor(glm::vec3(0.0f));
					yAxisLabel->SetTextAlignment(TextAlignment::Center);
					elementCount++;
					m_YAxisLabels.push_back(yAxisLabel);
				}
				break;
			}
			case GraphType::Bar:
			{
				m_XAxisTitle = CreateRef<UILabel>(glm::vec2(150.0f, -100.0f), m_WorldSize * 2.0f);
				m_XAxisTitle->SetText(data.XAxisLabel);
				m_XAxisTitle->SetElementIndex(elementCount);
				m_XAxisTitle->SetZIndex(0.5f);
				m_XAxisTitle->SetTextAlignment(TextAlignment::Center);
				m_XAxisTitle->SetColor(glm::vec3(0.0f));
				elementCount++;

				m_YAxisTitle = CreateRef<UILabel>(glm::vec2(-100.0f, 0.0f), m_WorldSize * 2.0f);
				m_YAxisTitle->SetText(data.YAxisLabel);
				m_YAxisTitle->SetElementIndex(elementCount);
				m_YAxisTitle->SetZIndex(0.5f);
				m_YAxisTitle->SetColor(glm::vec3(0.0f));
				m_YAxisTitle->SetTextAlignment(TextAlignment::Left);
				m_YAxisTitle->SetRotation(90.f);
				elementCount++;

				glm::vec2 graphMin = { 0.0f, 0.0f };                   // bottom-left in local element space
				glm::vec2 graphMax = { m_WorldSize.x, m_WorldSize.y }; // top-right
				float numBars = (float)data.BarData.Data.size();
				float barWidth = (graphMax.x - graphMin.x) / numBars;
				float graphHeight = graphMax.y - graphMin.y;

				for (int i = 0; i < data.BarData.XAxis.size(); i++)
				{
					// Center label on the bar
					float x = graphMin.x + i * barWidth + barWidth * 0.5f;
					float y = graphMin.y - 20.0f; // offset below the graph

					Ref<UILabel> xAxisLabel = CreateRef<UILabel>(glm::vec2(x, y), m_WorldSize / 2.0f);
					xAxisLabel->SetText(data.BarData.XAxis[i]);
					xAxisLabel->SetElementIndex(elementCount);
					xAxisLabel->SetZIndex(0.5f);
					xAxisLabel->SetColor(glm::vec3(0.0f));
					xAxisLabel->SetRotation(45.0f);
					xAxisLabel->SetTextAlignment(TextAlignment::Center);
					elementCount++;
					m_XAxisLabels.push_back(xAxisLabel);
				}

				float minY = data.Range.MinY;
				float maxY = data.Range.MaxY;

				for (int i = 0; i < data.BarData.YAxis.size(); i++)
				{
					// Compute normalized value
					float value = std::stof(data.BarData.YAxis[i]); // convert label string to number if needed
					float yNorm = (value - minY) / (maxY - minY);
					float y = graphMin.y + yNorm * graphHeight;
					float x = graphMin.x - 30.0f; // offset left of the graph

					Ref<UILabel> yAxisLabel = CreateRef<UILabel>(glm::vec2(x, y), m_WorldSize);
					yAxisLabel->SetText(data.BarData.YAxis[i]);
					yAxisLabel->SetElementIndex(elementCount);
					yAxisLabel->SetZIndex(0.5f);
					yAxisLabel->SetColor(glm::vec3(0.0f));
					yAxisLabel->SetTextAlignment(TextAlignment::Center);
					elementCount++;
					m_YAxisLabels.push_back(yAxisLabel);
				}
				break;
			}
			case GraphType::Pie:
			{
				m_LegendLabel = CreateRef<UILabel>(glm::vec2(450.0f, 250.0f), m_WorldSize * 2.0f);
				m_LegendLabel->SetText("Legend");
				m_LegendLabel->SetElementIndex(elementCount);
				m_LegendLabel->SetZIndex(0.5f);
				m_LegendLabel->SetTextAlignment(TextAlignment::Center);
				m_LegendLabel->SetColor(glm::vec3(0.0f));
				elementCount++;

				for (int i = 0; i < data.PieData.Sections.size(); i++)
				{
					Ref<UILabel> sectionLabel = CreateRef<UILabel>(glm::vec2(400.0f, ((i + 1) * -25.0f) + 245.0f), m_WorldSize / 1.2f);
					
					std::ostringstream dataStream;
					dataStream << std::fixed << std::setprecision(2) << data.PieData.Sections[i].Data;

					std::string label = data.PieData.Sections[i].Label + " (" + dataStream.str() + ")";
					sectionLabel->SetText(label);
					sectionLabel->SetElementIndex(elementCount);
					sectionLabel->SetZIndex(0.5f);
					sectionLabel->SetColor(glm::vec3(0.0f));
					sectionLabel->SetTextAlignment(TextAlignment::Left);
					elementCount++;
					m_LegendData.push_back(sectionLabel);

					Ref<UIImage> colorIcon = CreateRef<UIImage>(glm::vec2(375.0f, ((i + 1) * -25.0f) + 250.0f), m_WorldSize / 1.2f);
					colorIcon->SetImage("Resources/Textures/White.png");
					colorIcon->SetElementIndex(elementCount);
					colorIcon->SetColor(glm::vec4(data.PieData.Sections[i].Color.x, data.PieData.Sections[i].Color.y, data.PieData.Sections[i].Color.z, 1.0f));
					elementCount++;
					m_LegendColors.push_back(colorIcon);
				}

				break;
			}
			default:
				break;
		}

	}

	void UIGraph::SetIsHidden(bool hidden)
	{
		m_IsHidden = hidden;
		m_GraphBG->SetIsHidden(hidden);
		m_GraphTitle->SetIsHidden(hidden);

		switch (m_GraphData.Type)
		{
			case GraphType::Line:
			{
				for (auto& label : m_XAxisLabels)
				{
					label->SetIsHidden(hidden);
				}

				for (auto& label : m_YAxisLabels)
				{
					label->SetIsHidden(hidden);
				}

				m_XAxisTitle->SetIsHidden(hidden);
				m_YAxisTitle->SetIsHidden(hidden);
				break;
			}
			case GraphType::Bar:
			{
				for (auto& label : m_XAxisLabels)
				{
					label->SetIsHidden(hidden);
				}

				for (auto& label : m_YAxisLabels)
				{
					label->SetIsHidden(hidden);
				}

				m_XAxisTitle->SetIsHidden(hidden);
				m_YAxisTitle->SetIsHidden(hidden);
				break;
			}
			case GraphType::Pie:
			{
				m_LegendLabel->SetIsHidden(hidden);

				for (auto& label : m_LegendData)
				{
					label->SetIsHidden(hidden);
				}

				for (auto& image : m_LegendColors)
				{
					image->SetIsHidden(hidden);
				}

				break;
			}
			default:
				break;
		}
		
	}

	void UIGraph::SetDisableEvents(bool disableEvents)
	{
		m_DisableEvents = disableEvents;
		m_GraphBG->SetDisableEvents(disableEvents);
		m_GraphTitle->SetDisableEvents(disableEvents);

		switch (m_GraphData.Type)
		{
			case GraphType::Line:
			{
				for (auto& label : m_XAxisLabels)
				{
					label->SetDisableEvents(disableEvents);
				}

				for (auto& label : m_YAxisLabels)
				{
					label->SetDisableEvents(disableEvents);
				}

				m_XAxisTitle->SetDisableEvents(disableEvents);
				m_YAxisTitle->SetDisableEvents(disableEvents);
				break;
			}
			case GraphType::Bar:
			{
				for (auto& label : m_XAxisLabels)
				{
					label->SetDisableEvents(disableEvents);
				}

				for (auto& label : m_YAxisLabels)
				{
					label->SetDisableEvents(disableEvents);
				}

				m_XAxisTitle->SetDisableEvents(disableEvents);
				m_YAxisTitle->SetDisableEvents(disableEvents);
				break;
			}
			case GraphType::Pie:
			{
				m_LegendLabel->SetDisableEvents(disableEvents);

				for (auto& label : m_LegendData)
				{
					label->SetDisableEvents(disableEvents);
				}

				for (auto& image : m_LegendColors)
				{
					image->SetDisableEvents(disableEvents);
				}

				break;
			}
			default:
				break;
		}
	}

	void UIGraph::SetZIndex(float zIndex)
	{
		m_ZIndex = zIndex;
		m_GraphBG->SetZIndex(zIndex);
		m_GraphTitle->SetZIndex(zIndex + 0.5f);

		switch (m_GraphData.Type)
		{
			case GraphType::Line:
			{
				for (auto& label : m_XAxisLabels)
				{
					label->SetZIndex(zIndex + 0.5f);
				}

				for (auto& label : m_YAxisLabels)
				{
					label->SetZIndex(zIndex + 0.5f);
				}

				m_XAxisTitle->SetZIndex(zIndex + 0.5f);
				m_YAxisTitle->SetZIndex(zIndex + 0.5f);
				break;
			}
			case GraphType::Bar:
			{
				for (auto& label : m_XAxisLabels)
				{
					label->SetZIndex(zIndex + 0.5f);
				}

				for (auto& label : m_YAxisLabels)
				{
					label->SetZIndex(zIndex + 0.5f);
				}

				m_XAxisTitle->SetZIndex(zIndex + 0.5f);
				m_YAxisTitle->SetZIndex(zIndex + 0.5f);
				break;
			}
			case GraphType::Pie:
			{
				m_LegendLabel->SetZIndex(zIndex + 0.5f);
			
				for (auto& label : m_LegendData)
				{
					label->SetZIndex(zIndex + 0.5f);
				}

				for (auto& image : m_LegendColors)
				{
					image->SetZIndex(zIndex + 0.2f);
				}

				break;
			}
			default:
				break;
		}
	}
}