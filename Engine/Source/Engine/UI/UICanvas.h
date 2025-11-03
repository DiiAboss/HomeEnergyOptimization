#pragma once
#include <glm/glm.hpp>

#include "HomeEnergy.h"

namespace HomeEnergy
{
	class UIElement;
	class UICanvas
	{
	public:

	private:
		glm::vec2 m_Size;
		glm::vec2 m_ReferenceSize;
		std::vector<Ref<UIElement>> m_ChildElements;
	};
}

