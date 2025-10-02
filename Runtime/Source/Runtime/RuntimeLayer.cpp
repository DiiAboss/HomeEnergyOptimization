#include "RuntimeLayer.h"
#include "Engine/UI/UIElement.h"
#include <imgui.h>

namespace HomeEnergy
{
	RuntimeLayer::RuntimeLayer(std::string name) : Layer(name)
	{
		m_UIManager = CreateRef<UIManager>();
	}

	void RuntimeLayer::OnAttach()
	{

	}

	void RuntimeLayer::OnDetach()
	{

	}

	void RuntimeLayer::OnImGuiRender()
	{
		// Do nothing

		ImGui::Begin("Test");

		if (ImGui::Button("Add UI Element"))
		{
			m_UIManager->PushUIElement(CreateRef<UIElement>(glm::vec2(0.0f), glm::vec2(0.5f)));
		}

		int idCount = 0;
		for (auto element : m_UIManager->GetUIElements())
		{
			ImGui::PushID(idCount + 145256);
			if (ImGui::CollapsingHeader("Element"))
			{
				ImGui::DragFloat2("Position", &element->m_Position[0], 0.001f);
				ImGui::DragFloat2("Size", &element->m_Size[0], 0.001f);
			}
			ImGui::PopID();
			idCount++;
		}

		ImGui::End();

	}

	void RuntimeLayer::OnRender()
	{
		m_UIManager->RenderElements();
	}
}