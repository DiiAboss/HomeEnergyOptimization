#pragma once
#include "Engine/Core/Layer.h"

namespace HomeEnergy
{
	class EditorLayer : public Layer
	{
	public:
		EditorLayer(std::string name);

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnImGuiRender() override;

		void ImGuiStart();
		void ImGuiEnd();

	protected:
	};
}
