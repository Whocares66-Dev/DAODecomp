#pragma once

namespace Graphics
{
// Screenshot region passed by value through the driver and the render command ring.
struct Rect
{
    int x, y, width, height;
};
} // namespace Graphics
