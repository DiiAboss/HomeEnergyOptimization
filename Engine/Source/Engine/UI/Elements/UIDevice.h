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
		bool IsOn = false;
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
		virtual void Render(Ref<Shader> shader) override;

		void InitialzeDevice(DeviceProperties properties, Ref<UIManager> manager, int& elementCount);

		DeviceProperties& GetDeviceProperties() { return m_DeviceProperties; }

	private:
		Ref<UIImage> m_DeviceImage;
		Ref<UILabel> m_DeviceTitle;

		DeviceProperties m_DeviceProperties;
	};
}

