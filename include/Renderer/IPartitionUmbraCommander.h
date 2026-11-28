#pragma once

#include "Graphics/IMemoryFootprint.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h" // verified class header (tools/adopt.py)
#include <xmmintrin.h>
#include "Graphics/IMemoryFootprint.h" // verified class header (tools/adopt.py)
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
    unsigned unk4, unk8;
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
    }                                           // slot 0, 0x00451CD0
    virtual void command(unsigned int command); // new slot 1, matched, 0x004552A0
    __forceinline IPartitionUmbraCommander() : Umbra::Commander()
    {
        partition8 = 0;
        reinterpret_cast<Stub *>(&unkC)->ClearDword_0x0();
    }
    static void EnsureInstance();
    void MarkObjectInPartition(Graphics::IBaseObject *object);
    void MarkNodeInPartition(Graphics::IRenderableNode *node, Graphics::IBaseObject *bounds);
    ShadowMaps::Partition *partition8; // +0x8 own, 2 files; also: int unk8 (own, 1 files)
    unsigned unkC;                     // +0xC own, 1 files [width from tsv]; also: unsigned int unkC
                                       // (own, 1 files), int unkC (own, 1 files)
    unsigned unk10;                    // +0x10 own, 1 files [width from tsv]; also: unsigned int
                                       // unk10 (own, 1 files), int unk10 (own, 1 files)
};
} // namespace Renderer
