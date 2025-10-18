#include "RuntimeLayer.h"
#include "Engine/UI/UIElement.h"
#include "Engine/UI/Elements/UIImage.h"
#include "Engine/UI/Elements/UILabel.h"
#include "Engine/UI/Elements/UIContainer.h"
#include "Engine/UI/Elements/UIDevicePreview.h"
#include "Engine/UI/Elements/UIDevice.h"
#include "Engine/UI/Elements/UIGridContainer.h"
#include <imgui.h>

#include "Engine/Renderer/Framebuffer.h"

#include "Engine/Core/SaveSystem.h"
#include "Engine/Core/Window.h"

#include <stdio.h>
#include <curl/curl.h>

#include <string>
#include <iostream>
#include <thread>
#include <Engine/UI/Elements/UIDevice.h>

namespace HomeEnergy
{
	struct MemoryStruct
	{
		char* memory;
		size_t size;
	};

	class JsonDataStruct
	{
	public:
		JsonDataStruct() = default;
		std::string JSONData;
		std::string Response;
	};

	static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp);

	void sendToN8N(JsonDataStruct* jsonData)
	{
		CURL* curl = curl_easy_init();

		if (curl)
		{
			curl_easy_setopt(curl, CURLOPT_URL, "https://diiaboss.app.n8n.cloud/webhook-test/energy-data");

			struct curl_slist* headers = NULL;
			headers = curl_slist_append(headers, "Content-Type: application/json");
			curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

			curl_easy_setopt(curl, CURLOPT_POSTFIELDS, jsonData->JSONData.c_str());
			curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
			curl_easy_setopt(curl, CURLOPT_WRITEDATA, &jsonData->Response);

			curl_easy_perform(curl);
			curl_slist_free_all(headers);
			curl_easy_cleanup(curl);
		}
	}

	RuntimeLayer::RuntimeLayer(std::string name) : Layer(name)
	{
		m_UIManager = CreateRef<UIManager>();
		//LoadUI();

		// Libcurl Test

	}

	void RuntimeLayer::OnAttach()
	{
		Application::Get().GetWindow()->GetWidth();
		m_Grid = CreateRef<UIGridContainer>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2.0f) - 256, Application::Get().GetWindow()->GetHeight() / 1.25f), glm::vec2(0.5f));
		m_Grid->SetMaxStep(150);
		m_Grid->SetElementIndex(m_ElementCount);
		m_ElementCount++;

		Ref<UILabel> title = CreateRef<UILabel>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2.0f), Application::Get().GetWindow()->GetHeight() / 1.1f), glm::vec2(1000.0f));
		title->SetText("Smart Home Energy Optimizer");
		title->SetElementIndex(m_ElementCount);
		m_ElementCount++;
		m_UIManager->PushUIElement(title);
		m_UIManager->PushUIElement(m_Grid);

		InitializeElementPreview();
	}

	void RuntimeLayer::OnDetach()
	{

	}

	void RuntimeLayer::OnUpdate()
	{
		m_UIManager->UpdateElements();
		m_ElementPreview->Update();
	}

	void RuntimeLayer::OnImGuiRender()
	{
		static bool dockspaceOpen = true;
		static bool opt_fullscreen_persistant = true;
		bool opt_fullscreen = opt_fullscreen_persistant;
		static ImGuiDockNodeFlags dockspace_flags = ImGuiDockNodeFlags_None;

		// We are using the ImGuiWindowFlags_NoDocking flag to make the parent window not dockable into,
		// because it would be confusing to have two docking targets within each others.
		ImGuiWindowFlags window_flags = ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoDocking;
		if (opt_fullscreen)
		{
			ImGuiViewport* viewport = ImGui::GetMainViewport();
			ImGui::SetNextWindowPos(viewport->Pos);
			ImGui::SetNextWindowSize(viewport->Size);
			ImGui::SetNextWindowViewport(viewport->ID);
			ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
			ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
			window_flags |= ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove;
			window_flags |= ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;
		}

		if (dockspace_flags & ImGuiDockNodeFlags_PassthruCentralNode)
			window_flags |= ImGuiWindowFlags_NoBackground;

		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
		ImGui::Begin("DockSpace Demo", &dockspaceOpen, window_flags);
		ImGui::PopStyleVar();

		if (opt_fullscreen)
			ImGui::PopStyleVar(2);

		// DockSpace
		ImGuiIO& io = ImGui::GetIO();
		ImGuiStyle& style = ImGui::GetStyle();
		float minWinSizeX = style.WindowMinSize.x;
		style.WindowMinSize.x = 370.0f;

		if (io.ConfigFlags & ImGuiConfigFlags_DockingEnable)
		{
			ImGuiID dockspace_id = ImGui::GetID("MyDockSpace");
			ImGui::DockSpace(dockspace_id, ImVec2(0.0f, 0.0f), dockspace_flags);
		}

		style.WindowMinSize.x = minWinSizeX;

		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2{ 0, 0 });
		{

			ImGui::Begin("Viewport");
			auto viewportMinRegion = ImGui::GetWindowContentRegionMin();
			auto viewportMaxRegion = ImGui::GetWindowContentRegionMax();
			auto viewportOffset = ImGui::GetWindowPos();
			m_ViewportBounds[0] = { viewportMinRegion.x + viewportOffset.x, viewportMinRegion.y + viewportOffset.y };
			m_ViewportBounds[1] = { viewportMaxRegion.x + viewportOffset.x, viewportMaxRegion.y + viewportOffset.y };

			ImVec2 viewportPanelSize = ImGui::GetContentRegionAvail();
			m_ViewportSize = { viewportPanelSize.x, viewportPanelSize.y };

			ImVec2 viewportPanelPosition = ImGui::GetWindowPos();
			m_ViewportPosition = { viewportPanelPosition.x, viewportPanelPosition.y };

			uint32_t textureID = Application::Get().GetFramebuffer()->GetColorAttachmentRendererID(0);
			ImGui::Image((void*)textureID, ImVec2{ m_ViewportSize.x, m_ViewportSize.y }, ImVec2{ 0, 1 }, ImVec2{ 1, 0 });

			ImGui::End();
		}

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
			if (ImGui::Combo("Type", &current, deviceTypes, IM_ARRAYSIZE(deviceTypes)))
			{
				m_DeviceType = static_cast<DeviceType>(current);
			}

			if (ImGui::Button("Add Device"))
			{
				Ref<UIDevice> container = CreateRef<UIDevice>(glm::vec2(0.0f), glm::vec2(0.5f));
				container->SetElementIndex(m_ElementCount);
				m_ElementCount++;
				Ref<UIImage> image = CreateRef<UIImage>(glm::vec2(0.0f), glm::vec2(950.0f));
				image->SetElementIndex(m_ElementCount);
				m_ElementCount++;
				Ref<UILabel> label = CreateRef<UILabel>(glm::vec2(0.0f, -75.0f), glm::vec2(950.0f));
				label->SetElementIndex(m_ElementCount);
				m_ElementCount++;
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

		ImGui::Begin("Selected Test");

		if (m_SelectedElement)
		{
			if (m_SelectedElement->GetType() == ElementType::Container)
			{
				UIContainer* container = dynamic_cast<UIContainer*>(m_SelectedElement.get());

				for (auto& childElement : container->GetChildren())
				{
					if (childElement->GetType() == ElementType::Text)
					{
						UILabel* label = dynamic_cast<UILabel*>(childElement.get());
						ImGui::Text(label->GetText().c_str());
					}
				}
			}
		}

		ImGui::End();

		ImGui::Begin("N8N Controller");

		if (ImGui::Button("Test N8N"))
		{
			std::string jsonData = R"({
        "timestamp": "2025-10-11T20:00:00",
        "hour": 20,
        "occupancy": 8,
        "total_power_w": 6750,
        "building_id": "fraser",
        "devices": [
            {"id": "light_101", "type": "light", "status": "on", "power_w": 60}
		 ]
		})";

			JsonDataStruct* data = new JsonDataStruct();
			data->JSONData = jsonData;
			std::thread my_thread(sendToN8N, data);

			my_thread.join();

			m_ResponseCount++;
			std::cout << "#" + std::to_string(m_ResponseCount) + " response from n8n : \n" << data->Response << std::endl;
		}

		ImGui::End();
	}

	void RuntimeLayer::OnRender()
	{
		if (FramebufferSpecification spec = Application::Get().GetFramebuffer()->GetSpecification();
			m_ViewportSize.x > 0.0f && m_ViewportSize.y > 0.0f && // zero sized framebuffer is invalid
			(spec.Width != m_ViewportSize.x || spec.Height != m_ViewportSize.y))
		{
			Application::Get().GetFramebuffer()->Resize((uint32_t)m_ViewportSize.x, (uint32_t)m_ViewportSize.y);
		}

		Application::Get().GetFramebuffer()->Bind();
		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		Application::Get().GetFramebuffer()->ClearAttachment(1, -1);
		m_UIManager->RenderElements(m_HoveredElement);

		// Mouse Picking
		auto [mx, my] = ImGui::GetMousePos();
		mx -= m_ViewportBounds[0].x;
		my -= m_ViewportBounds[0].y;
		glm::vec2 viewportSize = m_ViewportBounds[1] - m_ViewportBounds[0];
		my = viewportSize.y - my;
		int mouseX = (int)mx;
		int mouseY = (int)my;

		if (mouseX >= 0 && mouseY >= 0 && mouseX < (int)viewportSize.x && mouseY < (int)viewportSize.y)
		{
			int pixelData = -1;
			pixelData = Application::Get().GetFramebuffer()->ReadPixel(1, mouseX, mouseY);

			if (pixelData > -1)
			{
				Ref<UIElement> element = m_UIManager->GetElementByIndex(pixelData);

				if (element)
				{
					if (element->GetParentIndex() != -1)
					{
						m_HoveredElement = m_UIManager->GetElementByIndex(element->GetParentIndex());
					}
					else
					{
						m_HoveredElement = element;
					}
				}
			}
			else
			{
				m_HoveredElement = nullptr;
			}
		}

		if (m_ElementPreviewOpened)
		{
			m_ElementPreview->Render(m_UIManager->GetUIShader());
		}

		Application::Get().GetFramebuffer()->Unbind();
	}

	void RuntimeLayer::OnEvent(Event& e)
	{
		EventDispatcher dispatcher(e);
		dispatcher.Dispatch<WindowResizeEvent>(HENG_BIND_EVENT_FN(RuntimeLayer::OnWindowResize));
		dispatcher.Dispatch<KeyPressedEvent>(HENG_BIND_EVENT_FN(RuntimeLayer::OnKeyPressed));
		dispatcher.Dispatch<MouseButtonPressedEvent>(HENG_BIND_EVENT_FN(RuntimeLayer::OnMouseButtonPressed));
	}


	void RuntimeLayer::InitializeElementPreview()
	{
		m_ElementPreview = CreateRef<UIDevicePreview>(glm::vec2((Application::Get().GetWindow()->GetWidth() / 2.0f), Application::Get().GetWindow()->GetHeight() / 2.0f), glm::vec2(5000,7500));
	}

	bool RuntimeLayer::OnWindowResize(WindowResizeEvent& e)
	{
		return true;
	}

	bool RuntimeLayer::OnKeyPressed(KeyPressedEvent& e)
	{
		if (e.GetRepeatCount() > 0)
			return false;

		bool control = Input::IsKeyDown(HENG_KEY_LEFT_CONTROL) || Input::IsKeyDown(HENG_KEY_RIGHT_CONTROL);
		bool shift = Input::IsKeyDown(HENG_KEY_LEFT_SHIFT) || Input::IsKeyDown(HENG_KEY_RIGHT_SHIFT);
	}

	bool RuntimeLayer::OnMouseButtonPressed(MouseButtonPressedEvent& e)
	{
		if (e.GetMouseButton() == MouseCode::Button0)
		{
			if (m_HoveredElement)
			{
				m_ElementPreviewOpened = true;
				m_SelectedElement = m_HoveredElement;

				if (m_SelectedElement->GetType() == ElementType::Container)
				{
					UIContainer* container = dynamic_cast<UIContainer*>(m_SelectedElement.get());

					for (auto& childElement : container->GetChildren())
					{
						if (childElement->GetType() == ElementType::Text)
						{
							UILabel* label = dynamic_cast<UILabel*>(childElement.get());
							m_ElementPreview->SetTitle(label->GetText());
						}
					}
				}
			}
			else
			{
				m_ElementPreviewOpened = false;
				m_SelectedElement = nullptr;
			}
		}

		return false;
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

			grid->SetElementIndex(m_ElementCount);
			m_ElementCount++;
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

	size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
	{
		((std::string*)userp)->append((char*)contents, size * nmemb);
		return size * nmemb;
	}
}