#pragma once
#include "HomeEnergy.h"
#include "Engine/UI/Elements/UIContainer.h"

namespace HomeEnergy
{
	class Font;
	class Shader;
	class UILabel;
	class UIDevicePreview : public UIContainer
	{
	public:
		UIDevicePreview(glm::vec2 position, glm::vec2 size);
		UIDevicePreview(glm::vec2 position, glm::vec2 size, UUID elementID);
		~UIDevicePreview();

		virtual void Update() override;
		virtual void Render(Ref<Shader> shader) override;

		void SetTitle(std::string title);

	protected:

		void CreateChildElements();

		Ref<Shader> m_TextShader;

		// Elements
		Ref<UILabel> m_TitleElement;
	};
}