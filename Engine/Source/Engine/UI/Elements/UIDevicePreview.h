#pragma once
#include "HomeEnergy.h"
#include "Engine/UI/Elements/UIContainer.h"

namespace HomeEnergy
{
	class Font;
	class Shader;
	class UILabel;
	class UIImage;
	class UIManager;
	class UIButton;
	class UIDevice;
	class UIImageButton;
	class UIGraph;
	class UIDevicePreview : public UIContainer
	{
	public:
		UIDevicePreview(glm::vec2 position, glm::vec2 size);
		UIDevicePreview(glm::vec2 position, glm::vec2 size, UUID elementID);
		~UIDevicePreview();

		void InitializePreview(Ref<UIManager> manager, int& elementCount);

		virtual void Update(float deltaTime) override;
		virtual void Render() override;

		virtual void SetIsHidden(bool hidden) override;
		virtual void SetDisableEvents(bool disableEvents) override;
		virtual void SetZIndex(float zIndex) override;

		void SetDevice(UIDevice* device);
		void SetTitle(std::string title);
		void SetMLWarn(bool warn);
		void SetIsOn(bool isOn);
		void SetMLReason(std::string reason);

	protected:

		void UpdatePreview();

		UIDevice* m_Device;

		// Elements
		Ref<UIImage> m_BGElement;
		Ref<UILabel> m_TitleElement;
		Ref<UIImage> m_DividerElement;

		// Data
		Ref<UIImageButton> m_MiniLineGraph;
		Ref<UIGraph> m_LargeLineGraph;

		bool m_ShowLineGraph = false;
	};
}