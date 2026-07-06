#include "Tab.h"

void JSDK::Tab::DockBegin()
{
	ImDrawList* draw = ImGui::GetWindowDrawList();

	ImU32 Col = IM_COL32(255, 255, 255, 255);
	ImU32 Colfill = IM_COL32(255, 255, 255, 100);

	static ImVec2 Possistion = ImVec2(50.f, 50.f);
	ImVec2 Size = ImVec2(500.f, 50.f);

	ImVec2 Min = Possistion;
	ImVec2 Max = ImVec2(Possistion.x + Size.x, Possistion.y + Size.y);


	draw->AddRect(Min, Max, Col, 5.f, 2.f);
	draw->AddRectFilled(Min, Max, Colfill, 5.f, 2.f);

	ImGui::SetCursorPos(ImVec2(Possistion.x + 10 , Possistion.y + 10));
	ImGui::Button("Tab1", ImVec2(50,30));

	if (ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left))
	{
		//Possistion.x += ImGui::GetIO().MouseDelta.x;
		//Possistion.y += ImGui::GetIO().MouseDelta.y;

		int tabs = 2;
		Array<const char*> TabNames = {"Ayoub", "test"};
		Tabs::TabsCreation(tabs, TabNames);
	}

}

void JSDK::Tabs::TabsCreation(int TabCount, Array<const char*>& TabsName)
{
	if (TabCount != TabsName.size())
	{
		std::cout << "wrong fucntion information given" << std::endl;
		return;
	}


	for (int Count = 0; Count < TabCount;)
	{
		ImGui::Button(TabsName[Count]);
		ImGui::SameLine();
		Count++;
	}
}