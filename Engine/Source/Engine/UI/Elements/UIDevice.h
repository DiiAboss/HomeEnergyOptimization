#pragma once
#include "HomeEnergy.h"
#include "Engine/UI/Elements/UIContainer.h"

namespace HomeEnergy
{
	enum class DeviceType
	{
		Light = 0,
		Fridge,
		HVAC,
		Washing,
		Dishwasher,
		Television,
		Coffee,
		Microwave,
		Heater
	};

	struct DeviceProperties
	{
		std::string Name = "";
		DeviceType Type = DeviceType::Light;

		// Data
		float Power = 0.0f;
		bool MLWarn = false;
		bool IsOn = false;
		std::string MLReason = "";
	};

	class UIImage;
	class UILabel;
	class UIButton;
	class UIToggle;
	class UIManager;
	class UIDevice : public UIContainer
	{
	public:
		UIDevice(glm::vec2 position, glm::vec2 size);
		UIDevice(glm::vec2 position, glm::vec2 size, UUID elementID);
		~UIDevice();

		virtual void Update(float deltaTime) override;
		virtual void Render() override;

		void InitialzeDevice(DeviceProperties properties, Ref<UIManager> manager, int& elementCount);

		DeviceProperties& GetDeviceProperties() { return m_DeviceProperties; }

		

	private:
		DeviceProperties m_DeviceProperties;
		Ref<UIImage> m_DeviceBG;
		Ref<UILabel> m_DeviceTitle;
		Ref<UILabel> m_DeviceStatus;
		Ref<UILabel> m_DevicePower;
		Ref<UILabel> m_DeviceMode;
		Ref<UIButton> m_DeviceSwitchMode;
		Ref<UIToggle> m_DeviceToggle;
	};
}

