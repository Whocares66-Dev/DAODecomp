#pragma once

#include "Graphics/IMemoryFootprint.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"
#include <xmmintrin.h>
#pragma intrinsic(_ReadWriteBarrier)

#include "Umbra/Commander.h"

#include "Renderer/ShadowMaps/Partition.h"
#include "Graphics/IRenderableNode.h"

namespace Math
{
class Sphere;
}
namespace Graphics
{
struct IRenderableNode_data
{
    unsigned partitionMask, frameStamp;
    int stamp;
};
} // namespace Graphics

#include "Math/Vector3f.h"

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
    struct PartitionMaskStorage
    {
        unsigned value;
        __declspec(noinline) PartitionMaskStorage() throw() : value(0)
        {
        }
    };
    __forceinline IPartitionUmbraCommander() : Umbra::Commander()
    {
        partition = 0;
        reinterpret_cast<PartitionMaskStorage *>(&partitionMask)->PartitionMaskStorage::PartitionMaskStorage();
    }
    static void EnsureInstance();
    void MarkObjectInPartition(Graphics::IBaseObject *object);
    void MarkNodeInPartition(Graphics::IRenderableNode *node, Graphics::IBaseObject *bounds);
    ShadowMaps::Partition *partition; // +0x08
    unsigned partitionMask;           // +0x0C
    unsigned frameStamp;              // +0x10
};
} // namespace Renderer
