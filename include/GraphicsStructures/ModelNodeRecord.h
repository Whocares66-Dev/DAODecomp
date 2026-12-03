#pragma once
// GraphicsStructures::ModelNodeRecord: one named node of a model with its
// position, 0x38 bytes (the vector's element stride: _Copy_opt 0x0058C3A0 `add
// esi, 0x38`; allocate 0x0058C2B0 n*0x38). No virtual functions. The copy
// constructor 0x0058C230 copies the two dwords, the string (0x004C2510), a
// dword at +0x24 and the vector (0x00933D70, Math::VectorUA4f's copy
// constructor). What the dwords at +0 and +4 hold is not settled by the copy.
#include "ECBase/ECString.h"
#include "Math/VectorUA4f.h"
#include <stddef.h>

namespace GraphicsStructures
{
class ModelNodeRecord
{
  public:
    ModelNodeRecord(const ModelNodeRecord &other); // 0x0058C230, ret 4

    int nodeKind;          // +0x00
    int nodeFlags;         // +0x04
    ECBase::ECString name; // +0x08
    int nodeIndex;         // +0x24
    Math::VectorUA4f vec;  // +0x28
};
typedef char GraphicsStructures_ModelNodeRecord_off_vec[offsetof(ModelNodeRecord, vec) == 0x28 ? 1 : -1];
typedef char GraphicsStructures_ModelNodeRecord_size[sizeof(ModelNodeRecord) == 0x38 ? 1 : -1];
} // namespace GraphicsStructures
