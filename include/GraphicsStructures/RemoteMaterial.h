#pragma once
#include "Math/Vector4f.h"
#include "ECBase/ECString.h"

namespace GraphicsStructures
{
class Object;
}

namespace GraphicsStructures
{
class RemoteMaterial
{
  public:
    void *GetChannelField(int id);
    // 0x00542F70: the tint copied member-wise, the name by the pool string's copy
    // constructor 0x004C2510
    RemoteMaterial(Object *ownerObject, const ECBase::ECString &decalName, const Math::Vector4f &tint,
                   float fresnelFalloff, bool invertFresnel, float alpha);
    Math::Vector4f tint;
    ECBase::ECString decalName; // +0x10 (copied by 0x004C2510, the pool string's
                                // copy constructor)
    float fresnelFalloff;       // +0x2C own, 2 files; also: float f2c (used, 1 files)
    bool invertFresnel;         // +0x30 own, 2 files
    char pad_0031[0x3];         // +0x31 unproven
    float alpha;                // +0x34 own, 2 files; also: float f34 (used, 1 files)
    Object *owner;              // +0x38 own, 1 files; also: GraphicsStructures::Object* owner
                                // (structs.csv, 1 files)
    char pad_003C[0x4];         // +0x3C to the end, unproven
};
} // namespace GraphicsStructures
