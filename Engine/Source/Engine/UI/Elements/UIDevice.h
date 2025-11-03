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
		bool MLWarn = false;
		bool IsOn = false;
		std::string MLReason = "";
	};

	class UIImage;
	class UILabel;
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

		Ref<UIImage> GetDeviceImage() { return m_DeviceImage; }
		Ref<UIImage> GetWarnImage() { return m_DeviceWarn; }

	private:
		Ref<UIImage> m_DeviceImage;
		Ref<UILabel> m_DeviceTitle;
		Ref<UIImage> m_DeviceWarn;

		DeviceProperties m_DeviceProperties;

		// Icons
		Ref<Texture> m_LightOnIcon;
		Ref<Texture> m_LightOffIcon;
	};
}

