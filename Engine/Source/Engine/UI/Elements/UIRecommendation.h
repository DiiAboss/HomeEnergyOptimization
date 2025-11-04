#pragma once
#include "HomeEnergy.h"
#include "Engine/UI/Elements/UIContainer.h"

namespace HomeEnergy
{
	class UIImage;
	class UILabel;
	class UIBlock;
	class UIButton;
	class UIManager;
	class UIRecommendation : public UIContainer
	{
	public:
		UIRecommendation(glm::vec2 position, glm::vec2 size);
		UIRecommendation(glm::vec2 position, glm::vec2 size, UUID elementID);
		~UIRecommendation();

		virtual void Update(float deltaTime) override;
		virtual void Render() override;

		void Initialize(Ref<UIManager> manager, int& elementCount);

	private:
		Ref<UIImage> m_BG;
		Ref<UILabel> m_DeviceTitle;
		Ref<UIBlock> m_PreBlock;
		Ref<UIBlock> m_PostBlock;
		Ref<UILabel> m_MLReason;
		Ref<UIButton> m_ApplyButton;
		Ref<UIButton> m_IgnoreButton;
	};
}

