#pragma once
#include "HomeEnergy.h"
#include <glm/glm.hpp>
#include "Engine/Core/UUID.h"
#include "Engine/Renderer/RendererAPI.h"

namespace HomeEnergy
{
	enum class ElementType
	{
		Button = 0,
		Image,
		Text,
		Grid,
		Container,
		Preview,
		Device
	};

	class Mesh;
	class Texture;
	class Shader;
	class UIElement
	{
	public:
		UIElement() = default;
		UIElement(glm::vec2 position, glm::vec2 size);
		UIElement(glm::vec2 position, glm::vec2 size, UUID elementID);

		virtual void Update(float deltaTime);
		virtual void Render();

		virtual ElementType GetType() { return m_Type; }

		virtual UUID GetElementID() { return m_ElementID; }

		virtual int GetElementIndex() { return m_ElementIndex; }
		virtual void SetElementIndex(int elementIndex) { m_ElementIndex = elementIndex; }

		virtual int GetParentIndex() { return m_ParentIndex; }
		virtual void SetParentIndex(int parentIndex) { m_ParentIndex = parentIndex; }

		virtual glm::vec2 GetPosition() { return m_WorldPosition; }
		virtual glm::vec2 GetLocalPosition() { return m_LocalPosition; }
		virtual glm::vec2 GetSize() { return m_WorldSize; }
		virtual glm::vec2 GetLocalSize() { return m_LocalSize; }

		virtual void SetPosition(glm::vec2 position) { m_WorldPosition = position; }
		virtual void SetLocalPosition(glm::vec2 position) { m_LocalPosition = position; }

		virtual float GetZIndex() { return m_ZIndex; }
		virtual void SetZIndex(float zIndex) { m_ZIndex = zIndex; }

		virtual void SetSize(glm::vec2 size) { m_WorldSize = size; }
		virtual void SetLocalSize(glm::vec2 size) { m_LocalSize = size; }

		virtual bool IsHovered() { return m_IsHovered; }
		virtual void SetIsHovered(bool hovered) { m_IsHovered = hovered; }

		virtual bool IsPressed() { return m_IsPressed; }
		virtual void SetIsPressed(bool pressed) { m_IsPressed = pressed; }

		virtual bool IsHidden() { return m_IsHidden; }
		virtual void SetIsHidden(bool hidden) { m_IsHidden = hidden; }

		virtual glm::vec4 GetHoveredColor() { return m_HoveredColor; }
		virtual void SetHoveredColor(glm::vec4 color) { m_HoveredColor = color; }

		virtual glm::vec4 GetPressedColor() { return m_PressedColor; }
		virtual void SetPressedColor(glm::vec4 color) { m_PressedColor = color; }

		virtual bool GetDisableEvents() { return m_DisableEvents; }
		virtual void SetDisableEvents(bool disableEvents) { m_DisableEvents = disableEvents; }

	protected:
		glm::vec2 m_WorldPosition;
		glm::vec2 m_LocalPosition;
		float m_ZIndex = 0.0f;

		glm::vec2 m_WorldSize;
		glm::vec2 m_LocalSize;
		ElementType m_Type;
		UUID m_ElementID;
		int m_ElementIndex;
		int m_ParentIndex = -1;

		bool m_IsHovered = false;
		bool m_IsPressed = false;

		float m_SelectAnimTime = 0.15f;
		float m_SelectAnimTimer = 0.0f;

		bool m_IsHidden = false;

		glm::vec4 m_HoveredColor = glm::vec4(1.0f);
		glm::vec4 m_PressedColor = glm::vec4(1.0f);

		bool m_DisableEvents = false;
	};
}
