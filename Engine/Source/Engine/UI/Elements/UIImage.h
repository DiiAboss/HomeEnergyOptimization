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
		~UIImage();

		virtual void Update(float deltaTime) override;
		virtual void Render(Ref<Shader> shader) override;

		void SetImage(std::filesystem::path path);
		void SetImage(Ref<Texture> image);
		std::filesystem::path GetImagePath() { return m_ImagePath; }

	private:
		Ref<Mesh> m_UIMesh;
		Ref<Texture> m_Texture;
		std::filesystem::path m_ImagePath;
	};
}
