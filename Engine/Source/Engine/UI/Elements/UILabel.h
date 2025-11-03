#pragma once
#include "HomeEnergy.h"
#include "Engine/UI/UIElement.h"

namespace HomeEnergy
{
	class Font;
	class UILabel : public UIElement
	{
	public:
		UILabel(glm::vec2 position, glm::vec2 size);
		UILabel(glm::vec2 position, glm::vec2 size, UUID elementID);
		UILabel(glm::vec2 position, glm::vec2 size, std::string text);
		~UILabel();

		virtual void Update(float deltaTime) override;
		virtual void Render() override;

		std::string& GetText() { return m_Text; }
		void SetText(std::string text) { m_Text = text; }

		glm::vec3 GetColor() { return m_Color; }
		void SetColor(glm::vec3 color) { m_Color = color; }

		Ref<Font> GetFont() { return m_Font; }

	private:
		std::string m_Text;
		Ref<Font> m_Font;
		glm::vec3 m_Color = glm::vec3(1.0f);
	};
}
