#pragma once
// GraphicsStructures::ObjectParams: the parameters of one scene-object
// construction (ConstructObjectTask carries one at +0x20; ModelPlacement one at
// +0xB0). No RTTI, no virtual function.
//
// Size 0x8C, from the members that follow it where it is embedded:
// - ConstructObjectTask: the ObjectParams is built in place at +0x20
// (constructor 0x005774A0 calls the copy constructor
//   0x00576E90 on [esi+0x20], 0x005774ED) and the next members are at +0xAC and
//   +0xB0 (0x00577500, 0x005774FA): 0x20 + 0x8C;
// - ModelPlacement: unkB0 is followed by unk13C: 0xB0 + 0x8C;
// and the last member, the array at +0x7C, is 0x10 bytes (0x7C + 0x10 = 0x8C).
// Layout from the constructor 0x00578170, the copy constructor 0x00576E90, the
// assignment 0x00576F40 and the destructor 0x00576A60, which touch the same
// members in the same order: ECString at +0x00 and +0x1C (0x004C0D90, copy
// 0x004C2510, assign 0x004C2AB0), three words at +0x38 (-1), +0x3C (-1), +0x40
// (0), ECString at +0x44 and +0x60, and at +0x7C ECDynArray<MeshLightmapRecord>
// (constructor 0x00577430 with push 0; copy 0x00576D20; _Tidy 0x00577310).
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Math/VectorUA4f.h"
#include <stddef.h>

#include "Math/VectorUA4f.h"

// One lightmap atlas of a scene object (ModelPlacement::ReadLightmapAtlases
// 0x00A29690 fills them): 0x48 bytes, a name, a 4-float vector and a path. The
// default constructor (0x005730C0, shared by every unit that resizes the array)
// builds the two strings only.
struct MeshLightmapRecord
{
    MeshLightmapRecord() : vec(Math::VectorUA4f::Uninitialized)
    {
    }
    MeshLightmapRecord(const ECBase::ECString &n, const void *v, const ECBase::ECString &p) : name(n), vec(v), path(p)
    {
    }
    ECBase::ECString name;
    Math::VectorUA4f vec;
    ECBase::ECString path;
};

namespace GraphicsStructures
{
class ObjectParams
{
  public:
    ObjectParams();                           // 0x00578170
    ObjectParams(const ObjectParams &source); // 0x00576E90, ret 4
    ~ObjectParams();                          // 0x00576A60
    // 0x00576F40, ret 4: assigns each member in order, no self test (the implicit
    // memberwise assignment), returns this
    ObjectParams &operator=(const ObjectParams &source);

    ECBase::ECString name;                         // +0x00
    ECBase::ECString name2;                        // +0x1C
    int objectId;                                  // +0x38: -1 in the constructor
    int detailParam;                               // +0x3C: -1 in the constructor
    int groupsMask;                                // +0x40: 0 in the constructor
    ECBase::ECString word;                         // +0x44
    ECBase::ECString pool;                         // +0x60
    ECBase::ECDynArray<MeshLightmapRecord> meshes; // +0x7C
};
typedef char ObjectParams_size[sizeof(ObjectParams) == 0x8C ? 1 : -1];
typedef char ObjectParams_off_name2[offsetof(ObjectParams, name2) == 0x1C ? 1 : -1];
typedef char ObjectParams_off_objectId[offsetof(ObjectParams, objectId) == 0x38 ? 1 : -1];
typedef char ObjectParams_off_detailParam[offsetof(ObjectParams, detailParam) == 0x3C ? 1 : -1];
typedef char ObjectParams_off_groupsMask[offsetof(ObjectParams, groupsMask) == 0x40 ? 1 : -1];
typedef char ObjectParams_off_word[offsetof(ObjectParams, word) == 0x44 ? 1 : -1];
typedef char ObjectParams_off_pool[offsetof(ObjectParams, pool) == 0x60 ? 1 : -1];
typedef char ObjectParams_off_meshes[offsetof(ObjectParams, meshes) == 0x7C ? 1 : -1];
} // namespace GraphicsStructures
