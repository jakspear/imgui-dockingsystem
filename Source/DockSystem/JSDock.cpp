#include "JSDock.h"

#include <algorithm>

using namespace JS;

namespace
{
	const unsigned int DockSpecificFlags =
		static_cast<unsigned int>(DockFlags::TOP) |
		static_cast<unsigned int>(DockFlags::CENTER) |
		static_cast<unsigned int>(DockFlags::BOTTOM) |
		static_cast<unsigned int>(DockFlags::LEFT) |
		static_cast<unsigned int>(DockFlags::RIGHT);

	struct DockTarget
	{
		DockFlags Flag = DockFlags::NONE;
		const char* Label = "";
		ImVec2 PanelPos = ImVec2(0.f, 0.f);
		ImVec2 PanelSize = ImVec2(0.f, 0.f);
	};

	struct DockTargetList
	{
		DockTarget Items[5];
		int Count = 0;
	};

	ImVec2 Add(ImVec2 Left, ImVec2 Right)
	{
		return ImVec2(Left.x + Right.x, Left.y + Right.y);
	}

	ImVec2 Subtract(ImVec2 Left, ImVec2 Right)
	{
		return ImVec2(Left.x - Right.x, Left.y - Right.y);
	}

	ImVec2 Multiply(ImVec2 Value, float Scale)
	{
		return ImVec2(Value.x * Scale, Value.y * Scale);
	}

	ImVec2 Max(ImVec2 Value, ImVec2 Min)
	{
		return ImVec2((std::max)(Value.x, Min.x), (std::max)(Value.y, Min.y));
	}

	ImVec2 BottomRight(ImVec2 Pos, ImVec2 Size)
	{
		return Add(Pos, Size);
	}

	bool HasFlag(DockFlags Flags, DockFlags Flag)
	{
		return (static_cast<unsigned int>(Flags) & static_cast<unsigned int>(Flag)) != 0;
	}

	const char* DockFlagName(DockFlags Flag)
	{
		switch (Flag)
		{
		case DockFlags::TOP: return "TOP";
		case DockFlags::CENTER: return "CENTER";
		case DockFlags::BOTTOM: return "BOTTOM";
		case DockFlags::LEFT: return "LEFT";
		case DockFlags::RIGHT: return "RIGHT";
		case DockFlags::NONE: return "NONE";
		case DockFlags::ALL: return "ALL";
		default: return "UNKNOWN";
		}
	}

	bool NormalizeDockFlags(DockFlags Flags, DockFlags& NormalizedFlags)
	{
		unsigned int RawFlags = static_cast<unsigned int>(Flags);
		bool HasAllFlag = (RawFlags & static_cast<unsigned int>(DockFlags::ALL)) != 0;
		unsigned int SelectedDockFlags = RawFlags & DockSpecificFlags;

		if (HasAllFlag && SelectedDockFlags != 0)
		{
			std::cout << "DockSystem Error : <ALL> cannot be used with other dock flags" << std::endl;
			return false;
		}

		if (!HasAllFlag && SelectedDockFlags == DockSpecificFlags)
		{
			std::cout << "DockSystem Error : Use <ALL> instead of adding every dock flag" << std::endl;
			return false;
		}

		NormalizedFlags = HasAllFlag ? static_cast<DockFlags>(DockSpecificFlags) : static_cast<DockFlags>(SelectedDockFlags);
		return true;
	}

	void AddTarget(DockTargetList& Targets, DockFlags Flag, const char* Label, ImVec2 PanelPos, ImVec2 PanelSize)
	{
		if (Targets.Count >= 5)
		{
			return;
		}

		DockTarget& Target = Targets.Items[Targets.Count++];
		Target.Flag = Flag;
		Target.Label = Label;
		Target.PanelPos = PanelPos;
		Target.PanelSize = PanelSize;
	}

	DockTargetList BuildTargets(DockFlags Flags, ImVec2 MinPanelSize)
	{
		DockTargetList Targets;

		ImVec2 WindowPos = ImGui::GetWindowPos();
		ImVec2 ContentMin = Add(WindowPos, ImGui::GetWindowContentRegionMin());
		ImVec2 ContentMax = Add(WindowPos, ImGui::GetWindowContentRegionMax());
		ImVec2 ContentSize = Subtract(ContentMax, ContentMin);

		float SideWidth = (std::max)(ContentSize.x * 0.25f, MinPanelSize.x);
		float HeaderHeight = (std::max)(ContentSize.y * 0.25f, MinPanelSize.y);
		float MiddleY = ContentMin.y + HeaderHeight;
		float MiddleHeight = (std::max)(ContentSize.y - HeaderHeight * 2.f, MinPanelSize.y);

		ImVec2 CenterSize = Max(ImVec2(ContentSize.x - SideWidth * 2.f, MiddleHeight), MinPanelSize);

		if (HasFlag(Flags, DockFlags::TOP))
		{
			AddTarget(Targets, DockFlags::TOP, "TOP",
				ContentMin,
				Max(ImVec2(ContentSize.x, HeaderHeight), MinPanelSize));
		}

		if (HasFlag(Flags, DockFlags::LEFT))
		{
			AddTarget(Targets, DockFlags::LEFT, "LEFT",
				ImVec2(ContentMin.x, MiddleY),
				Max(ImVec2(SideWidth, MiddleHeight), MinPanelSize));
		}

		if (HasFlag(Flags, DockFlags::RIGHT))
		{
			AddTarget(Targets, DockFlags::RIGHT, "RIGHT",
				ImVec2(ContentMax.x - SideWidth, MiddleY),
				Max(ImVec2(SideWidth, MiddleHeight), MinPanelSize));
		}

		if (HasFlag(Flags, DockFlags::BOTTOM))
		{
			AddTarget(Targets, DockFlags::BOTTOM, "BOTTOM",
				ImVec2(ContentMin.x, ContentMax.y - HeaderHeight),
				Max(ImVec2(ContentSize.x, HeaderHeight), MinPanelSize));
		}

		if (HasFlag(Flags, DockFlags::CENTER))
		{
			AddTarget(Targets, DockFlags::CENTER, "CENTER",
				ImVec2(ContentMin.x + SideWidth, MiddleY),
				CenterSize);
		}

		return Targets;
	}

	bool IsMouseOverTarget(const DockTarget& Target)
	{
		return ImGui::IsMouseHoveringRect(Target.PanelPos, BottomRight(Target.PanelPos, Target.PanelSize), false);
	}

	void DrawDockPreview(const DockTarget& Target, bool Hovered)
	{
		ImDrawList* DrawList = ImGui::GetWindowDrawList();
		ImVec2 TargetMax = BottomRight(Target.PanelPos, Target.PanelSize);
		ImU32 FillColor = Hovered ? IM_COL32(80, 160, 255, 90) : IM_COL32(80, 160, 255, 34);
		ImU32 BorderColor = Hovered ? IM_COL32(120, 190, 255, 230) : IM_COL32(120, 190, 255, 120);
		ImU32 TextColor = Hovered ? IM_COL32(235, 245, 255, 255) : IM_COL32(170, 205, 235, 180);
		ImVec2 TextSize = ImGui::CalcTextSize(Target.Label);
		ImVec2 TextPos = Add(Target.PanelPos, Multiply(Subtract(Target.PanelSize, TextSize), 0.5f));

		DrawList->AddRectFilled(Target.PanelPos, TargetMax, FillColor, 4.f);
		DrawList->AddRect(Target.PanelPos, TargetMax, BorderColor, 4.f, 0, 2.f);
		DrawList->AddText(TextPos, TextColor, Target.Label);
	}

	DockResult DrawTarget(const DockTarget& Target, bool CanDock)
	{
		DockResult Result;
		bool Hovered = IsMouseOverTarget(Target);

		DrawDockPreview(Target, Hovered);

		if (CanDock && Hovered && ImGui::IsMouseReleased(ImGuiMouseButton_Left))
		{
			Result.Docked = true;
			Result.Dock = Target.Flag;
			Result.Pos = Target.PanelPos;
			Result.Size = Target.PanelSize;
		}

		return Result;
	}

	void ApplyDockResult(DockPanel& Panel, const DockResult& Result)
	{
		if (!Result.Docked)
		{
			return;
		}

		Panel.Pos = Result.Pos;
		Panel.Size = Result.Size;
		Panel.DockedTo = Result.Dock;
	}

	void UpdateDockedPanelRect(DockPanel& Panel)
	{
		if (Panel.DockedTo == DockFlags::NONE || Panel.Dragging)
		{
			return;
		}

		DockTargetList Targets = BuildTargets(Panel.DockedTo, Panel.MinSize);

		for (int i = 0; i < Targets.Count; i++)
		{
			if (Targets.Items[i].Flag == Panel.DockedTo)
			{
				Panel.Pos = Targets.Items[i].PanelPos;
				Panel.Size = Targets.Items[i].PanelSize;
				return;
			}
		}
	}
}

bool JSDK::DrawPanel(DockPanel& Panel)
{
	if (!Panel.Visible)
	{
		Panel.Dragging = false;
		return false;
	}

	UpdateDockedPanelRect(Panel);

	ImGui::SetCursorScreenPos(Panel.Pos);
	ImGui::BeginChild(Panel.Name, Panel.Size, true);

	ImGui::SetCursorPos(ImVec2(0.f, 0.f));
	ImGui::Text("%s", Panel.Name);
	ImGui::SameLine();

	float DragArea = ImGui::GetContentRegionAvail().x - 20.f;
	DragArea = (std::max)(DragArea, 1.f);

	ImGui::Button("DragArea", ImVec2(DragArea, 20.f));

	if (ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left))
	{
		Panel.Pos.x += ImGui::GetIO().MouseDelta.x;
		Panel.Pos.y += ImGui::GetIO().MouseDelta.y;
		Panel.DockedTo = DockFlags::NONE;
		Panel.Dragging = true;
	}

	ImGui::SameLine();

	if (ImGui::Button("X", ImVec2(20.f, 20.f)))
	{
		Panel.Visible = false;
		Panel.Dragging = false;
	}

	ImGui::Text("Position X: %.1f, Y: %.1f", Panel.Pos.x, Panel.Pos.y);
	ImGui::Text("Size X: %.1f, Y: %.1f", Panel.Size.x, Panel.Size.y);

	if (Panel.DockedTo != DockFlags::NONE)
	{
		ImGui::Text("Docked: %s", DockFlagName(Panel.DockedTo));
	}

	ImGui::EndChild();

	return Panel.Dragging;
}

DockResult JSDK::DrawDockOverlay(DockPanel& Panel, DockFlags Flags)
{
	DockResult Result;
	DockFlags NormalizedFlags = DockFlags::NONE;

	if (!NormalizeDockFlags(Flags, NormalizedFlags) || NormalizedFlags == DockFlags::NONE)
	{
		return Result;
	}

	DockTargetList Targets = BuildTargets(NormalizedFlags, Panel.MinSize);

	for (int i = 0; i < Targets.Count; i++)
	{
		DockResult TargetResult = DrawTarget(Targets.Items[i], Panel.Dragging);

		if (TargetResult.Docked)
		{
			Result = TargetResult;
		}
	}

	return Result;
}

bool JSDK::UpdateDocking(DockPanel& Panel, DockFlags Flags)
{
	if (!Panel.Dragging)
	{
		return false;
	}

	DockResult Result = DrawDockOverlay(Panel, Flags);
	ApplyDockResult(Panel, Result);

	if (Result.Docked || ImGui::IsMouseReleased(ImGuiMouseButton_Left))
	{
		Panel.Dragging = false;
	}

	return Result.Docked;
}
