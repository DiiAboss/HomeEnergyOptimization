#pragma once
#include "HomeEnergy.h"
#include "Engine/UI/Elements/UIContainer.h"

namespace HomeEnergy
{
	struct RecomendationInformation
	{
		std::string DeviceTitle;
		std::string MLReason;
		bool TurnOn = false;
	};

	class UIImage;
	class UILabel;
	class UIBlock;
	class UIButton;
	class UIManager;
	class RuntimeLayer;
	class UIRecommendation : public UIContainer
	{
	public:
		UIRecommendation(glm::vec2 position, glm::vec2 size);
		UIRecommendation(glm::vec2 position, glm::vec2 size, UUID elementID);
		~UIRecommendation();

		virtual void Update(float deltaTime) override;
		virtual void Render() override;

		void Initialize(Ref<UIManager> manager, int& elementCount, RuntimeLayer* runtime, RecomendationInformation info);

		void SetIsDisabled(bool disabled) { m_IsDisabled = disabled; }
		bool GetIsDisabled() { return m_IsDisabled; }

		RecomendationInformation& GetRecomendationInformation() { return m_Info; }

	private:
		RecomendationInformation m_Info;

		RuntimeLayer* m_Runtime; // TEMP
		Ref<UIImage> m_BG;
		Ref<UILabel> m_DeviceTitle;
		Ref<UIBlock> m_PreBlock;
		Ref<UIBlock> m_PostBlock;
		Ref<UILabel> m_MLReason;
		Ref<UIButton> m_ApplyButton;
		Ref<UIButton> m_IgnoreButton;

		bool m_IsDisabled = false;
	};
}

