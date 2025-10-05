#pragma once
#include "HomeEnergy.h"
#include "Engine/UI/UIElement.h"

namespace HomeEnergy
{
	class UIGridContainer : public UIElement
	{
	public:
		UIGridContainer(glm::vec2 position, glm::vec2 size);
		UIGridContainer(glm::vec2 position, glm::vec2 size, UUID elementID);

		virtual void Update() override;
		virtual void Render(Ref<Shader> shader) override;

		void AddElement(Ref<UIElement> element);

		// Getters/Setters
		uint32_t GetColumns() { return m_Columns; }
		void SetColumns(uint32_t columns) { m_Columns = columns; }

		uint32_t GetMaxStep() { return m_MaxStep; }
		void SetMaxStep(uint32_t maxStep) { m_MaxStep = maxStep; }

		uint32_t GetMaxSize() { return m_MaxSize; }
		void SetMaxSize(uint32_t maxSize) { m_MaxSize = maxSize; }

		std::vector<Ref<UIElement>> GetChildren() { return m_Children; }

	private:
		uint32_t m_Columns = 4;
		uint32_t m_MaxStep = 128;
		uint32_t m_MaxSize = 1000;

		std::vector<Ref<UIElement>> m_Children;
	};
}

