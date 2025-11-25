#pragma once
#include "HomeEnergy.h"
#include "Engine/UI/UIElement.h"

namespace HomeEnergy
{
	enum class GraphType
	{
		Line = 0,
		Bar,
		Pie
	};

	struct GraphRange
	{
		float MinX = 0.0f;
		float MaxX = 1.0f;
		float MinY = 0.0f;
		float MaxY = 1.0f;
	};

	struct LineGraphData
	{
		std::vector<std::string> YAxis;
		std::vector<std::string> XAxis;
		std::vector<glm::vec2> Points;
	};

	struct BarGraphData
	{
		std::vector<std::string> YAxis;
		std::vector<std::string> XAxis;
		int NumberOfDataPerBar = 1;
		std::vector<float> Data;
	};

	struct PieSection
	{
		PieSection() = default;
		PieSection(std::string label, float data, glm::vec3 color)
		{
			Label = label;
			Data = data;
			Color = color;
		}

		glm::vec3 Color;
		std::string Label;
		float Data;
	};

	struct PieChartData
	{
		std::vector<PieSection> Sections;
	};

	struct GraphData
	{
		// General
		GraphType Type;
		std::string Title;
		std::string XAxisLabel;
		std::string YAxisLabel;

		GraphRange Range;

		// Line
		LineGraphData LineData;

		// Bar
		BarGraphData BarData;

		// Pie
		PieChartData PieData;
	};

	class Mesh;
	class UIManager;
	class UIImage;
	class UILabel;
	class UIGraph : public UIElement
	{
	public:
		UIGraph(glm::vec2 position, glm::vec2 size);
		UIGraph(glm::vec2 position, glm::vec2 size, UUID elementID);
		~UIGraph();

		virtual void Update(float deltaTime) override;
		virtual void Render() override;

		void InitializeGraph(Ref<UIManager> manager, int& elementCount, GraphData data);

		void UpdateGraphData(GraphData data);

		GraphData& GetGraphData() { return m_GraphData; }

		virtual void SetIsHidden(bool hidden) override;
		virtual void SetDisableEvents(bool disableEvents) override;
		virtual void SetZIndex(float zIndex) override;

	private:
		GraphData m_GraphData;

		Ref<UIImage> m_GraphBG;
		Ref<UILabel> m_GraphTitle;
		std::vector<Ref<UILabel>> m_XAxisLabels;
		std::vector<Ref<UILabel>> m_YAxisLabels;
		Ref<UILabel> m_XAxisTitle;
		Ref<UILabel> m_YAxisTitle;

		// Pie Chart
		Ref<UILabel> m_LegendLabel;
		std::vector<Ref<UILabel>> m_LegendData;
		std::vector<Ref<UIImage>> m_LegendColors;
	};
}

