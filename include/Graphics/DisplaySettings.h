#pragma once

// The display size and mode a graphics driver reports
// (D3DGraphicsDriver::GetDisplaySettings 0x00868420 returns it by value through
// a hidden pointer; ThreadedGraphicsDriver forwards it).
struct DisplaySettings
{
    int width;
    int height;
    bool windowed;
};
