#pragma once
#include "Engine/Core/Layer.h"
#include <Engine/UI/UIManager.h>

namespace HomeEnergy
{
	class RuntimeLayer : public Layer
	{
	public:
		RuntimeLayer(std::string name);

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnUpdate() override;
		virtual void OnImGuiRender() override;
		virtual void OnRender() override;

		void LoadUI();
		void SaveUI();

	protected:
		Ref<UIManager> m_UIManager;
	};
}

