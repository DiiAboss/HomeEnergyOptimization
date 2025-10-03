#include "RuntimeLayer.h"
#include "Engine/UI/UIElement.h"
#include "Engine/UI/Elements/UIImage.h"
#include "Engine/UI/Elements/UILabel.h"
#include <imgui.h>

#include "Engine/Renderer/Framebuffer.h"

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

		{
			ImGui::Begin("Test UI Images");

			if (ImGui::Button("Add UI Image"))
			{
				m_UIManager->PushUIElement(CreateRef<UIImage>(glm::vec2(0.0f), glm::vec2(0.5f)));
			}

			int idCount = 0;
			for (auto element : m_UIManager->GetUIElements())
			{
				if (element->GetType() == ElementType::Image)
				{
					ImGui::PushID(idCount + 145256);
					if (ImGui::CollapsingHeader("Element"))
					{
						glm::vec2 pos = element->GetPosition();
						if (ImGui::DragFloat2("Position", &pos[0], 1.0f))
						{
							element->SetPosition(pos);
						}

						glm::vec2 size = element->GetSize();
						if (ImGui::DragFloat2("Size", &size[0], 1.0f))
						{
							element->SetSize(size);
						}

					}
					ImGui::PopID();
					idCount++;
				}
			}

			ImGui::End();
		}

		{
			ImGui::Begin("Test UI Label");

			if (ImGui::Button("Add UI Label"))
			{
				m_UIManager->PushUIElement(CreateRef<UILabel>(glm::vec2(0.0f), glm::vec2(0.5f)));
			}

			int idCount = 0;
			for (auto element : m_UIManager->GetUIElements())
			{
				if (element->GetType() == ElementType::Text)
				{
					ImGui::PushID(idCount + 1452355256);
					if (ImGui::CollapsingHeader("Element"))
					{
						glm::vec2 pos = element->GetPosition();
						if (ImGui::DragFloat2("Position", &pos[0], 1.0f))
						{
							element->SetPosition(pos);
						}

						glm::vec2 size = element->GetSize();
						if (ImGui::DragFloat2("Size", &size[0], 1.0f))
						{
							element->SetSize(size);
						}

					}
					ImGui::PopID();
					idCount++;
				}
			}

			ImGui::End();
		}
	}

	void RuntimeLayer::OnRender()
	{
		m_UIManager->RenderElements();
	}
}