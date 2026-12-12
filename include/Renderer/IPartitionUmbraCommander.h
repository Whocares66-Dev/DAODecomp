#pragma once

#include "Graphics/IMemoryFootprint.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"
#include <xmmintrin.h>
#include "Umbra/Commander.h"

#include "Renderer/ShadowMaps/Partition.h"
#include "Graphics/IRenderableNode.h"

namespace Math
{
class Sphere;
}
struct __declspec(align(16)) Vector4
{
    float x, y, z, w;
};

struct UserPointer
{
    Graphics::IRenderableNode *node;
    Graphics::IBaseObject *object;
};

namespace Renderer
{
class IPartitionUmbraCommander : public Umbra::Commander
{
  public:
    virtual ~IPartitionUmbraCommander()
    {
    } // slot 0, 0x00451CD0
    virtual void command(unsigned int command); // new slot 1, matched, 0x004552A0
    __forceinline IPartitionUmbraCommander() : Umbra::Commander(), partition(0)
    {
    }
    static void EnsureInstance();
    void MarkObjectInPartition(Graphics::IBaseObject *object);
    void MarkNodeInPartition(Graphics::IRenderableNode *node, Graphics::IBaseObject *bounds);
    ShadowMaps::Partition *partition; // +0x08
    // GetFrameStamp resets this pair and IRenderableNode::data at 0x004518C0.
    Graphics::IRenderableNode::Head mark; // +0x0C, partition mask and frame stamp
};
} // namespace Renderer
