#pragma once

namespace Graphics
{
// Screenshot region passed by value through the driver and the render command ring.
struct Rect
{
    int x, y, width, height;
};
typedef char Rect_size[sizeof(Rect) == 0x10 ? 1 : -1];
} // namespace Graphics
