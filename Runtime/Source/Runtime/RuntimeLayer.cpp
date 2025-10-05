#include "RuntimeLayer.h"
#include "Engine/UI/UIElement.h"
#include "Engine/UI/Elements/UIImage.h"
#include "Engine/UI/Elements/UILabel.h"
#include "Engine/UI/Elements/UIGridContainer.h"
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

	void RuntimeLayer::OnUpdate()
	{
		m_UIManager->UpdateElements();
	}

	void RuntimeLayer::OnImGuiRender()
	{
		// Do nothing

		{
			ImGui::Begin("Test UI");

			if (ImGui::Button("Add UI Grid"))
			{
				m_UIManager->PushUIElement(CreateRef<UIGridContainer>(glm::vec2(0.0f), glm::vec2(0.5f)));
			}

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

						if (ImGui::Button("Add to Grid"))
						{
							for (auto element2 : m_UIManager->GetUIElements())
							{
								if (element2->GetType() == ElementType::Grid)
								{
									UIGridContainer* grid = dynamic_cast<UIGridContainer*>(element2.get());
									grid->AddElement(element);
								}
							}
						}
					}
					ImGui::PopID();
					idCount++;
				}
			}

			if (ImGui::Button("Add UI Label"))
			{
				m_UIManager->PushUIElement(CreateRef<UILabel>(glm::vec2(0.0f), glm::vec2(0.5f)));
			}

			int idCount2 = 0;
			for (auto element : m_UIManager->GetUIElements())
			{
				if (element->GetType() == ElementType::Text)
				{
					ImGui::PushID(idCount2 + 1452355256);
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

						if (ImGui::Button("Add to Grid"))
						{
							for (auto element2 : m_UIManager->GetUIElements())
							{
								if (element2->GetType() == ElementType::Grid)
								{
									UIGridContainer* grid = dynamic_cast<UIGridContainer*>(element2.get());
									grid->AddElement(element);
								}
							}
						}
					}
					ImGui::PopID();
					idCount++;
				}
			}

			ImGui::End();
		}

		ImGui::Begin("Edit Grid Container");

		int idCount = 0;
		for (auto element : m_UIManager->GetUIElements())
		{
			if (element->GetType() == ElementType::Grid)
			{
				UIGridContainer* grid = dynamic_cast<UIGridContainer*>(element.get());
				ImGui::PushID(idCount + 1463643755256);
				glm::vec2 pos = element->GetPosition();
				if (ImGui::DragFloat2("Position", &pos[0], 1.0f))
				{
					element->SetPosition(pos);
				}

				int columns = (int)grid->GetColumns();
				if (ImGui::DragInt("Columns", &columns, 1.0f))
				{
					grid->SetColumns((uint32_t)columns);
				}

				int step = (int)grid->GetMaxStep();
				if (ImGui::DragInt("Max Step", &step, 1.0f))
				{
					grid->SetMaxStep((uint32_t)step);
				}

				int maxSize = (int)grid->GetMaxSize();
				if (ImGui::DragInt("Max Size", &maxSize, 1.0f))
				{
					grid->SetMaxSize((uint32_t)maxSize);
				}
				
				ImGui::PopID();
				idCount++;
			}
		}

		ImGui::End();
	}

	void RuntimeLayer::OnRender()
	{
		m_UIManager->RenderElements();
	}
}