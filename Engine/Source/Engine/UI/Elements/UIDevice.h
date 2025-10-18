#pragma once
#include "HomeEnergy.h"
#include "Engine/UI/Elements/UIContainer.h"

namespace HomeEnergy
{
	struct DeviceProperties
	{
		std::string Name;
		DeviceType Type;
	};

	class UIImage;
	class UILabel;
	class UIDevice : public UIContainer
	{
	public:
		UIDevice(glm::vec2 position, glm::vec2 size, DeviceProerties properties, Ref<UIManager> manager, int elementCount);
		UIDevice(glm::vec2 position, glm::vec2 size, UUID elementID, DeviceProerties properties, Ref<UIManager> manager, int elementCount);
		~UIDevice();

		virtual void Update() override;
		virtual void Render(Ref<Shader> shader) override;

		void InitialzeElements();

	private:
		Ref<UIImage> m_DeviceImage;
		Ref<UILabel> m_DeviceTitle;

		DeviceProperties m_DeviceProperties;
	};
}

