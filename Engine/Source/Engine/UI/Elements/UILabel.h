#pragma once
#include "HomeEnergy.h"
#include "Engine/UI/UIElement.h"

namespace HomeEnergy
{
	enum class TextAlignment
	{
		Left = 0,
		Center,
		Right
	};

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

		float GetRotation() { return m_Rotation; }
		void SetRotation(float rotation) { m_Rotation = rotation; }

		TextAlignment& GetTextAlignment() { return m_Alignment; }
		void SetTextAlignment(TextAlignment alignment) { m_Alignment = alignment; }

		bool GetIsBold() { return m_IsBold; }
		void SetIsBold(bool isBold) { m_IsBold = isBold; }

	private:
		std::string m_Text;
		TextAlignment m_Alignment = TextAlignment::Left;
		float m_Rotation = 0.0f;
		glm::vec3 m_Color = glm::vec3(1.0f);
		bool m_IsBold = false;
	};
}
