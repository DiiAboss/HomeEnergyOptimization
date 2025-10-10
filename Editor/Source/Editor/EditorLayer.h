#pragma once
#include "Engine/Core/Layer.h"
#include <glm/glm.hpp>
namespace HomeEnergy
{
	class EditorLayer : public Layer
	{
	public:
		EditorLayer(std::string name);

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnUpdate() override;
		virtual void OnImGuiRender() override;
		virtual void OnRender() override;
		virtual void OnEvent(Event& e) override;

		void ImGuiStart();
		void ImGuiEnd();

	protected:
	};
}
