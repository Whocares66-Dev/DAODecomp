#pragma once
#include <stddef.h>
#include "ECBase/ECString.h"

namespace GraphicsStructures {
// Parameters of a scene-object construction (ConstructObjectTask carries one at +0x20). Constructor 0x00578170,
// copy constructor 0x00576E90, destructor 0x00576A60; sizeof 0x8C.
class ObjectParams {
public:
    ObjectParams();  // 0x00578170
    ObjectParams(const ObjectParams& source);  // 0x00576E90
    ~ObjectParams();  // 0x00576A60
    void* operator=(void* source);  // 0x00576F40

    ECBase::ECString name;  // +0x0
    ECBase::ECString name2;  // +0x1C
    int unk38;
    void* name3;  // +0x3C
    void* variant;  // +0x40
    ECBase::ECString word;  // +0x44
    ECBase::ECString pool;  // +0x60
    char meshes[0x10];  // +0x7C std::vector<MeshLightmapRecord> (element type has no header)
};
typedef char chk_ObjectParams_size[sizeof(ObjectParams) == 0x8C ? 1 : -1];
typedef char chk_ObjectParams_word[offsetof(ObjectParams, word) == 0x44 ? 1 : -1];
typedef char chk_ObjectParams_meshes[offsetof(ObjectParams, meshes) == 0x7C ? 1 : -1];
}
