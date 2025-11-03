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

	void UILabel::Render()
	{
        Application::Get().GetRendererAPI()->RenderUIElement(this);
	}
}