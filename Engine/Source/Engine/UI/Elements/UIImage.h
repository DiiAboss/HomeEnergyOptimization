#pragma once
#include "HomeEnergy.h"
#include "Engine/UI/UIElement.h"

namespace HomeEnergy
{
	class UIImage : public UIElement
	{
	public:
		UIImage(glm::vec2 position, glm::vec2 size);
		UIImage(glm::vec2 position, glm::vec2 size, UUID elementID);
		UIImage(glm::vec2 position, glm::vec2 size, std::filesystem::path path);

		virtual void Update() override;
		virtual void Render(Ref<Shader> shader) override;

	private:
		Ref<Mesh> m_UIMesh;
		Ref<Texture> m_Texture;
	};
}
