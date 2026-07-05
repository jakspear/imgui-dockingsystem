# ImGui Docking System

A lightweight custom docking overlay for Dear ImGui panels. It gives you a small, easy-to-control alternative to full ImGui docking when you only need draggable panels that snap into clean top, bottom, left, right, or center regions.

## Features

- Drag panels by their title bar area.
- Show dock previews only while a panel is being dragged.
- Drop onto real highlighted dock zones instead of tiny buttons.
- Dock panels to `TOP`, `BOTTOM`, `LEFT`, `RIGHT`, or `CENTER`.
- Use bit flags such as `DockFlags::TOP | DockFlags::LEFT | DockFlags::RIGHT`.
- Resize docked panels automatically when the viewport changes.
- Store panel state in a simple `DockPanel` struct.
- Prevent invalid flag combinations such as `DockFlags::ALL | DockFlags::TOP`.

## Example

```cpp
static JS::DockPanel Panel1 = {
    "Panel1",
    ImVec2(50.f, 50.f),
    ImVec2(500.f, 500.f),
    ImVec2(180.f, 120.f),
    true,
    false,
    JS::DockFlags::NONE
};

JS::JSDK::DrawPanel(Panel1);
JS::JSDK::UpdateDocking(Panel1, JS::DockFlags::ALL);
```

To expose only specific dock zones:

```cpp
JS::JSDK::UpdateDocking(
    Panel1,
    JS::DockFlags::TOP | JS::DockFlags::LEFT | JS::DockFlags::RIGHT
);
```

## Project Layout

- `Source/DockSystem/JSDock.h` - public docking API.
- `Source/DockSystem/JSDock.cpp` - docking targets, previews, and panel updates.
- `Source/Application/` - sample usage.
- `imgui/` - Dear ImGui source and DirectX 11/Win32 backends.

## Build

Open `DockingSystem.sln` in Visual Studio 2022 and build `Debug | x64` or `Release | x64`.

The project uses:

- C++20
- Dear ImGui
- Win32
- DirectX 11

## Why Use This?

Full ImGui docking is powerful, but it can be more than you need for a small tool UI. This project focuses on a simple workflow: drag a panel, see clear drop zones, release, and let the panel snap into place.
