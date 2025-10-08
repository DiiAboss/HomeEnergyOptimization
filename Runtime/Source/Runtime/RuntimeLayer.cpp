#include "RuntimeLayer.h"
#include "Engine/UI/UIElement.h"
#include "Engine/UI/Elements/UIImage.h"
#include "Engine/UI/Elements/UILabel.h"
#include "Engine/UI/Elements/UIContainer.h"
#include "Engine/UI/Elements/UIGridContainer.h"
#include <imgui.h>

#include "Engine/Renderer/Framebuffer.h"

#include "Engine/Core/SaveSystem.h"
#include "Engine/Core/Window.h"

namespace HomeEnergy
{
	RuntimeLayer::RuntimeLayer(std::string name) : Layer(name)
	{
		m_UIManager = CreateRef<UIManager>();
		LoadUI();
	}

	void RuntimeLayer::OnAttach()
	{
		Application::Get().GetWindow()->GetWidth();
		m_Grid = CreateRef<UIGridContainer>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2.0f) - 256, Application::Get().GetWindow()->GetHeight() / 1.25f), glm::vec2(0.5f));
		m_Grid->SetMaxStep(150);

		Ref<UILabel> title = CreateRef<UILabel>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2.0f), Application::Get().GetWindow()->GetHeight() / 1.1f), glm::vec2(1000.0f));
		title->SetText("Smart Home Energy Optimizer");
		m_UIManager->PushUIElement(title);
		m_UIManager->PushUIElement(m_Grid);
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
			ImGui::Begin("Device Manager");

			char buffer[256];
			strncpy_s(buffer, m_DeviceName.c_str(), sizeof(buffer));
			buffer[sizeof(buffer) - 1] = '\0';

			if (ImGui::InputText("Label", buffer, sizeof(buffer)))
			{
				m_DeviceName = buffer;
			}

			const char* deviceTypes[] = { "Light", "Camera", "Door" };

			int current = static_cast<int>(m_DeviceType);
			if (ImGui::Combo("Fruit", &current, deviceTypes, IM_ARRAYSIZE(deviceTypes)))
			{
				m_DeviceType = static_cast<DeviceType>(current);
			}

			if (ImGui::Button("Add Device"))
			{
				Ref<UIContainer> container = CreateRef<UIContainer>(glm::vec2(0.0f), glm::vec2(0.5f));
				Ref<UIImage> image = CreateRef<UIImage>(glm::vec2(0.0f), glm::vec2(950.0f));
				Ref<UILabel> label = CreateRef<UILabel>(glm::vec2(0.0f, -75.0f), glm::vec2(950.0f));
				label->SetText(m_DeviceName);

				switch (m_DeviceType)
				{
					case HomeEnergy::DeviceType::Light:
					{
						image->SetImage("Resources/Textures/LightOnIcon.png");
						break;
					}
					case HomeEnergy::DeviceType::Camera:
					{
						image->SetImage("Resources/Textures/CameraIcon.png");
						break;
					}
					case HomeEnergy::DeviceType::Door:
					{
						image->SetImage("Resources/Textures/DoorIcon.png");
						break;
					}
					default:
						break;
				}

				container->AddElement(image);
				container->AddElement(label);
				m_UIManager->PushUIElement(image);
				m_UIManager->PushUIElement(label);
				m_UIManager->PushUIElement(container);

				for (auto element2 : m_UIManager->GetUIElements())
				{
					if (element2->GetType() == ElementType::Grid)
					{
						UIGridContainer* grid = dynamic_cast<UIGridContainer*>(element2.get());
						grid->AddElement(container);
					}
				}

				m_DeviceType = DeviceType::Light;
				m_DeviceName = "";
			}

			ImGui::Separator();

			if (ImGui::CollapsingHeader("Devices"))
			{
				for (size_t i = 0; i < m_UIManager->GetUIElements().size(); ++i)
				{
					ImGui::PushID(i + 93428757249308);
					auto& element = m_UIManager->GetUIElements()[i];

					if (element)
					{
						if (element->GetType() == ElementType::Container)
						{
							UIContainer* container = dynamic_cast<UIContainer*>(element.get());

							for (auto& childElement : container->GetChildren())
							{
								if (childElement->GetType() == ElementType::Text)
								{
									UILabel* label = dynamic_cast<UILabel*>(childElement.get());
									ImGui::Text(label->GetText().c_str());
								}
							}

							ImGui::SameLine();
							if (ImGui::Button(("Remove Device")))
							{
								m_UIManager->RemoveElement(element);
								--i;
							}
						}
					}

					ImGui::PopID();
				}
			}

			//if (ImGui::Button("Add UI Container"))
			//{
			//	Ref<UIContainer> container = CreateRef<UIContainer>(glm::vec2(0.0f), glm::vec2(0.5f));
			//	Ref<UIImage> image = CreateRef<UIImage>(glm::vec2(0.0f), glm::vec2(0.5f));
			//	Ref<UILabel> label = CreateRef<UILabel>(glm::vec2(0.0f), glm::vec2(0.5f));

			//	container->AddElement(image);
			//	container->AddElement(label);
			//	m_UIManager->PushUIElement(image);
			//	m_UIManager->PushUIElement(label);
			//	m_UIManager->PushUIElement(container);

			//}

			//if (ImGui::CollapsingHeader("Containers"))
			//{
			//	int idCount2 = 0;
			//	for (auto element : m_UIManager->GetUIElements())
			//	{
			//		if (element->GetType() == ElementType::Container)
			//		{
			//			ImGui::PushID(idCount2 + 145232432256);
			//			if (ImGui::CollapsingHeader("Element"))
			//			{
			//				glm::vec2 pos = element->GetPosition();
			//				if (ImGui::DragFloat2("Position", &pos[0], 1.0f))
			//				{
			//					element->SetPosition(pos);
			//				}

			//				if (ImGui::Button("Add to Grid"))
			//				{
			//					for (auto element2 : m_UIManager->GetUIElements())
			//					{
			//						if (element2->GetType() == ElementType::Grid)
			//						{
			//							UIGridContainer* grid = dynamic_cast<UIGridContainer*>(element2.get());
			//							grid->AddElement(element);
			//						}
			//					}
			//				}
			//			}
			//			ImGui::PopID();
			//			idCount2++;
			//		}
			//	}
			//}

			//if (ImGui::Button("Add UI Grid"))
			//{
			//	m_UIManager->PushUIElement(CreateRef<UIGridContainer>(glm::vec2(0.0f), glm::vec2(0.5f)));
			//}

			///*if (ImGui::Button("Add UI Image"))
			//{
			//	m_UIManager->PushUIElement(CreateRef<UIImage>(glm::vec2(0.0f), glm::vec2(0.5f)));
			//}*/

			//if (ImGui::CollapsingHeader("Images"))
			//{
			//	int idCount = 0;
			//	for (auto element : m_UIManager->GetUIElements())
			//	{
			//		if (element->GetType() == ElementType::Image)
			//		{
			//			ImGui::PushID(idCount + 145256);
			//			if (ImGui::CollapsingHeader("Element"))
			//			{
			//				glm::vec2 pos = element->GetLocalPosition();
			//				if (ImGui::DragFloat2("Position", &pos[0], 1.0f))
			//				{
			//					element->SetLocalPosition(pos);
			//				}

			//				glm::vec2 size = element->GetSize();
			//				if (ImGui::DragFloat2("Size", &size[0], 1.0f))
			//				{
			//					element->SetSize(size);
			//				}

			//				UIImage* image = dynamic_cast<UIImage*>(element.get());

			//				char buffer[256];
			//				strncpy_s(buffer, image->GetImagePath().string().c_str(), sizeof(buffer));
			//				buffer[sizeof(buffer) - 1] = '\0';
			//				if (ImGui::InputText("Path", buffer, sizeof(buffer), ImGuiInputTextFlags_EnterReturnsTrue))
			//				{
			//					image->SetImage(buffer);
			//				}

			//				if (ImGui::Button("Add to Grid"))
			//				{
			//					for (auto element2 : m_UIManager->GetUIElements())
			//					{
			//						if (element2->GetType() == ElementType::Grid)
			//						{
			//							UIGridContainer* grid = dynamic_cast<UIGridContainer*>(element2.get());
			//							grid->AddElement(element);
			//						}
			//					}
			//				}
			//			}
			//			ImGui::PopID();
			//			idCount++;
			//		}
			//	}
			//}

			////if (ImGui::Button("Add UI Label"))
			////{
			////	m_UIManager->PushUIElement(CreateRef<UILabel>(glm::vec2(0.0f), glm::vec2(0.5f)));
			////}

			//if (ImGui::CollapsingHeader("Labels"))
			//{
			//	int idCount2 = 0;
			//	for (auto element : m_UIManager->GetUIElements())
			//	{
			//		if (element->GetType() == ElementType::Text)
			//		{
			//			ImGui::PushID(idCount2 + 1452355256);
			//			if (ImGui::CollapsingHeader("Element"))
			//			{
			//				glm::vec2 pos = element->GetLocalPosition();
			//				if (ImGui::DragFloat2("Position", &pos[0], 1.0f))
			//				{
			//					element->SetLocalPosition(pos);
			//				}

			//				glm::vec2 size = element->GetSize();
			//				if (ImGui::DragFloat2("Size", &size[0], 1.0f))
			//				{
			//					element->SetSize(size);
			//				}

			//				UILabel* label = dynamic_cast<UILabel*>(element.get());

			//				std::string text = label->GetText();

			//				// Make a writable buffer
			//				char buffer[256];
			//				strncpy_s(buffer, text.c_str(), sizeof(buffer));
			//				buffer[sizeof(buffer) - 1] = '\0';

			//				if (ImGui::InputText("Label", buffer, sizeof(buffer)))
			//				{
			//					label->SetText(buffer);
			//				}

			//				if (ImGui::Button("Add to Grid"))
			//				{
			//					for (auto element2 : m_UIManager->GetUIElements())
			//					{
			//						if (element2->GetType() == ElementType::Grid)
			//						{
			//							UIGridContainer* grid = dynamic_cast<UIGridContainer*>(element2.get());
			//							grid->AddElement(element);
			//						}
			//					}
			//				}
			//			}
			//			ImGui::PopID();
			//			idCount2++;
			//		}
			//	}
			//}
			ImGui::End();
		}

		ImGui::Begin("Edit Grid Container");

		int idCount = 0;
		for (auto element : m_UIManager->GetUIElements())
		{
			if (element)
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
		}

		//if (ImGui::Button("Save UI"))
		//{
		//	SaveUI();
		//}

		ImGui::End();
	}

	void RuntimeLayer::OnRender()
	{
		m_UIManager->RenderElements();
	}

	void RuntimeLayer::LoadUI()
	{
		YAML::Node data;
		try
		{
			data = YAML::LoadFile("Resources/Saves/Test.ui");
		}
		catch (YAML::ParserException e)
		{
			return;
		}

		auto elements = data["Elements"];

		// Load all non-grid elements
		uint32_t numberOfElements = SaveSystem::LoadValue<int>(elements, "NumberOfElements");

		for (int i = 0; i < numberOfElements; i++)
		{
			std::string indexValue = std::to_string(i) + "]";
			ElementType type = (ElementType)SaveSystem::LoadValue<int>(elements, "ElementType[" + indexValue);
			UUID elementID = SaveSystem::LoadValue<UUID>(elements, "ElementID[" + indexValue);
			glm::vec2 position = SaveSystem::LoadValue<glm::vec2>(elements, "ElementPosition[" + indexValue);
			glm::vec2 size = SaveSystem::LoadValue<glm::vec2>(elements, "ElementSize[" + indexValue);

			switch (type)
			{
				case HomeEnergy::ElementType::Button:
				{
					break;
				}
				case HomeEnergy::ElementType::Image:
				{
					m_UIManager->PushUIElement(CreateRef<UIImage>(position, size, elementID));
					break;
				}
				case HomeEnergy::ElementType::Text:
				{
					m_UIManager->PushUIElement(CreateRef<UILabel>(position, size, elementID));
					break;
				}
				default:
					break;
			}
		}

		// Load all grid elements
		uint32_t numberOfGrids = SaveSystem::LoadValue<int>(elements, "NumberOfGrids");

		for (int i = 0; i < numberOfGrids; i++)
		{
			std::string indexValue = std::to_string(i) + "]";
			ElementType type = (ElementType)SaveSystem::LoadValue<int>(elements, "GridType[" + indexValue);
			UUID elementID = SaveSystem::LoadValue<UUID>(elements, "GridID[" + indexValue);
			glm::vec2 position = SaveSystem::LoadValue<glm::vec2>(elements, "GridPosition[" + indexValue);
			glm::vec2 size = SaveSystem::LoadValue<glm::vec2>(elements, "GridSize[" + indexValue);
			int columns = SaveSystem::LoadValue<int>(elements, "GridColumns[" + indexValue);
			int maxStep = SaveSystem::LoadValue<int>(elements, "GridMaxStep[" + indexValue);
			int maxSize = SaveSystem::LoadValue<int>(elements, "GridMaxSize[" + indexValue);
			int numberOfChildren = SaveSystem::LoadValue<int>(elements, "GridNumberOfChildren[" + indexValue);

			Ref<UIGridContainer> grid = CreateRef<UIGridContainer>(position, size, elementID);
			grid->SetColumns(columns);
			grid->SetMaxStep(maxStep);
			grid->SetMaxSize(maxSize);

			// TODO(Jeff): Optimize this
			for (int i = 0; i < numberOfChildren; i++)
			{
				std::string childIndexValue = std::to_string(i) + "]";
				UUID childElementID = SaveSystem::LoadValue<UUID>(elements, "ChildID[" + childIndexValue);

				for (auto element : m_UIManager->GetUIElements())
				{
					if (element->GetElementID() == childElementID)
					{
						grid->AddElement(element);
						break;
					}
				}
			}

			m_UIManager->PushUIElement(grid);
		}
	}

	void RuntimeLayer::SaveUI()
	{
		// TODO(Jeff): Figure out better way to handle containers 
		YAML::Emitter out;
		out << YAML::BeginMap; // Root
		out << YAML::Key << "Elements" << YAML::Value;

		out << YAML::BeginMap; // Elements

		int nonGridCount = 0;
		for (auto element : m_UIManager->GetUIElements())
		{
			// Save all but Grids
			if (element->GetType() != ElementType::Grid)
			{
				nonGridCount++;
			}
		}

		SaveSystem::SaveValue(out, "NumberOfElements", nonGridCount);

		int count = 0;
		for (auto element : m_UIManager->GetUIElements())
		{
			// Save all but Grids
			if (element->GetType() != ElementType::Grid)
			{
				std::string indexValue = std::to_string(count) + "]";
				SaveSystem::SaveValue(out, "ElementType[" + indexValue, (int)element->GetType());
				SaveSystem::SaveValue(out, "ElementID[" + indexValue, element->GetElementID());
				SaveSystem::SaveValue(out, "ElementPosition[" + indexValue, element->GetPosition());
				SaveSystem::SaveValue(out, "ElementSize[" + indexValue, element->GetSize());
				count++;
			}
		}

		int gridCount = 0;
		for (auto element : m_UIManager->GetUIElements())
		{
			// Save all but Grids
			if (element->GetType() == ElementType::Grid)
			{
				gridCount++;
			}
		}

		SaveSystem::SaveValue(out, "NumberOfGrids", gridCount);

		count = 0;
		for (auto element : m_UIManager->GetUIElements())
		{
			// Save Grids
			if (element->GetType() == ElementType::Grid)
			{
				UIGridContainer* grid = dynamic_cast<UIGridContainer*>(element.get());
				std::string indexValue = std::to_string(count) + "]";
				SaveSystem::SaveValue(out, "GridType[" + indexValue, (int)element->GetType());
				SaveSystem::SaveValue(out, "GridID[" + indexValue, element->GetElementID());
				SaveSystem::SaveValue(out, "GridPosition[" + indexValue, element->GetPosition());
				SaveSystem::SaveValue(out, "GridSize[" + indexValue, element->GetSize());
				SaveSystem::SaveValue(out, "GridColumns[" + indexValue, grid->GetColumns());
				SaveSystem::SaveValue(out, "GridMaxStep[" + indexValue, grid->GetMaxStep());
				SaveSystem::SaveValue(out, "GridMaxSize[" + indexValue, grid->GetMaxSize());
				SaveSystem::SaveValue(out, "GridNumberOfChildren[" + indexValue, (int)grid->GetChildren().size());

				// Save Children IDs
				for (int i = 0; i < grid->GetChildren().size(); i++)
				{
					std::string childIndexValue = std::to_string(i) + "]";
					SaveSystem::SaveValue(out, "ChildID[" + childIndexValue, grid->GetChildren()[i]->GetElementID());
				}

				count++;
			}
		}

		out << YAML::EndMap; // Elements

		out << YAML::EndMap; // Root

		std::ofstream fout("Resources/Saves/Test.ui");
		fout << out.c_str();
	}
}