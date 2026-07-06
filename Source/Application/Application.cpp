#include "Application.h"
#include "../includes.h"
#include "../DockSystem/JSDock.h"
#include "..//Source/DockSystem/DockingTab/Tab.h"

using namespace JS;
using namespace JSDK;

void App::Render()
{
	static DockPanel Panel1 = {
		"Panel1",
		ImVec2(50.f, 50.f),
		ImVec2(500.f, 500.f),
		ImVec2(180.f, 120.f),
		true,
		false,
		DockFlags::NONE
	};

	ImGuiViewport* Viewport = ImGui::GetMainViewport();

	ImVec2 ViewportSize = Viewport->Size;
	ImVec2 ViewportPos = Viewport->Pos;

	ImGui::SetNextWindowPos(ViewportPos);
	ImGui::SetNextWindowSize(ViewportSize);
	ImGui::Begin("MainMenu", nullptr, ImGuiWindowFlags_NoCollapse);
	Tab::DockBegin();
	JSDK::DrawPanel(Panel1);
	JSDK::UpdateDocking(Panel1, DockFlags::ALL);

	ImGui::End();
}
