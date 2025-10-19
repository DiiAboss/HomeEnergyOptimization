#pragma once
#include "HomeEnergy.h"
#include <glm/glm.hpp>
#include "Engine/Core/UUID.h"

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

		virtual void Update();
		virtual void Render(Ref<Shader> shader);

		virtual ElementType GetType() { return m_Type; }

		virtual UUID GetElementID() { return m_ElementID; }

		virtual int GetElementIndex() { return m_ElementIndex; }
		virtual void SetElementIndex(int elementIndex) { m_ElementIndex = elementIndex; }

		virtual int GetParentIndex() { return m_ParentIndex; }
		virtual void SetParentIndex(int parentIndex) { m_ParentIndex = parentIndex; }

		virtual glm::vec2 GetPosition() { return m_WorldPosition; }
		virtual glm::vec2 GetLocalPosition() { return m_LocalPosition; }
		virtual glm::vec2 GetSize() { return m_Size; }

		virtual void SetPosition(glm::vec2 position) { m_WorldPosition = position; }
		virtual void SetLocalPosition(glm::vec2 position) { m_LocalPosition = position; }
		virtual void SetSize(glm::vec2 size) { m_Size = size; }

	protected:
		glm::vec2 m_WorldPosition;
		glm::vec2 m_LocalPosition;
		glm::vec2 m_Size;
		ElementType m_Type;
		UUID m_ElementID;
		int m_ElementIndex;
		int m_ParentIndex = -1;
	};
}
