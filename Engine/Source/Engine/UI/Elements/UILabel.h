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
		virtual void Render(Ref<Shader> shader) override;

		std::string GetText() { return m_Text; }
		void SetText(std::string text) { m_Text = text; }

	private:
		std::string m_Text;
		Ref<Font> m_Font;
		glm::vec3 m_Color;
	};
}
