#pragma once

#include "../includes.h"

namespace JS {

	enum DockFlags : unsigned int {

		NONE = 0,
		TOP = 1 << 0,
		CENTER = 1 << 1,
		BOTTOM = 1 << 2,
		LEFT = 1 << 3,
		RIGHT = 1 << 4,
		ALL = 1 << 5,
	};

	inline DockFlags operator|(DockFlags Left, DockFlags Right)
	{
		return static_cast<DockFlags>(static_cast<unsigned int>(Left) | static_cast<unsigned int>(Right));
	}

	inline DockFlags operator&(DockFlags Left, DockFlags Right)
	{
		return static_cast<DockFlags>(static_cast<unsigned int>(Left) & static_cast<unsigned int>(Right));
	}

	inline DockFlags& operator|=(DockFlags& Left, DockFlags Right)
	{
		Left = Left | Right;
		return Left;
	}

	struct DockPanel {

		const char* Name = "Panel";
		ImVec2 Pos = ImVec2(50.f, 50.f);
		ImVec2 Size = ImVec2(500.f, 500.f);
		ImVec2 MinSize = ImVec2(180.f, 120.f);
		bool Visible = true;
		bool Dragging = false;
		DockFlags DockedTo = NONE;
	};

	struct DockResult {

		bool Docked = false;
		DockFlags Dock = NONE;
		ImVec2 Pos = ImVec2(0.f, 0.f);
		ImVec2 Size = ImVec2(0.f, 0.f);
	};

	class JSDK {

	public:

		static bool DrawPanel(DockPanel& Panel);
		static DockResult DrawDockOverlay(DockPanel& Panel, DockFlags Flags = ALL);
		static bool UpdateDocking(DockPanel& Panel, DockFlags Flags = ALL);

	};

}
