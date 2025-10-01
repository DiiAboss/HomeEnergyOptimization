#pragma once
#include "Engine/Core/Layer.h"

namespace HomeEnergy
{
	class RuntimeLayer : public Layer
	{
	public:
		RuntimeLayer(std::string name);

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnImGuiRender() override;
	protected:
	};
}

