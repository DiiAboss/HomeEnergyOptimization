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
		virtual void Render() override;

		Ref<Texture> GetImage() { return m_Texture; }
		void SetImage(std::filesystem::path path);
		void SetImage(Ref<Texture> image);
		std::filesystem::path GetImagePath() { return m_ImagePath; }

		Ref<Mesh> GetMesh() { return m_UIMesh; }

		glm::vec4 GetColor() { return m_Color; }
		void SetColor(glm::vec4 color) { m_Color = color; }

	private:
		Ref<Mesh> m_UIMesh;
		Ref<Texture> m_Texture;
		std::filesystem::path m_ImagePath;
		glm::vec4 m_Color = glm::vec4(1.0f);
	};
}
