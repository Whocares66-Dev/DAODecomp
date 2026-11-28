#pragma once
// SpeedTree::FartherFromPoint: the comparison functor SortInstancesFarToNear
// passes to std::sort: the point is x, y, z.
namespace GraphicsStructures
{
class SpeedTreeInstance;
}

namespace SpeedTree
{
class FartherFromPoint
{
  public:
    int operator()(const GraphicsStructures::SpeedTreeInstance *a,
                   const GraphicsStructures::SpeedTreeInstance *b); // 0x0052D530

    float x; // +0x0
    float y; // +0x4
    float z; // +0x8
};
} // namespace SpeedTree
