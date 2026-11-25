#pragma once
// GraphicsStructures::SpawnVolumeCylinder: 0x20 bytes (the allocation at 0x00590A4A pushes 0x20 and the inline
// constructor in the same function stores the vftable 0x00AFB824 and the members below, 0x00590A5C..0x00590A77).
// RTTI base: SpawnVolume (+0). Vftable 3 slots: 0 the base's scalar deleting destructor 0x0058C5A0, 1 the base's
// 0x005C5E80 (Stub::ReturnFalse), 2 Sample 0x0053E540 (the base's slot is _purecall).
#include "SpawnVolume.h"

namespace GraphicsStructures {
class SpawnVolumeCylinder : public SpawnVolume {
public:
    float field_0x04;  // +0x04: stored by the constructor; read first by Sample (fld [ecx+4])
    float field_0x08;  // +0x08: stored by the constructor; Sample multiplies by it (fmul [ecx+8])
    char pad_000C[4];  // +0x0C: not stored by the constructor
    float field_0x10[3];  // +0x10, +0x14, +0x18: stored by the constructor; Sample reads them as a vector at ecx+0x10
    char pad_001C[4];  // +0x1C: not stored by the constructor
    virtual void Sample(Vector3* outPosition, Vector3* outNormal, bool within, bool invertNormals, bool normalsAsDirection);  // slot 2, 0x0053E540
};
}
typedef char GraphicsStructures__SpawnVolumeCylinder_size[sizeof(GraphicsStructures::SpawnVolumeCylinder) == 0x20 ? 1 : -1];
