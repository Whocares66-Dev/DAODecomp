#pragma once
// GraphicsStructures::SpawnVolumeCylinder: size 0x20 (the spawn-volume loader
// 0x00590A4A: `push 0x20; call 0x00413660`, then the vftable 0x00AFB824 stored
// at +0 and floats at +4, +8, +0x10, +0x14, +0x18 from the parsed values). RTTI
// base GraphicsStructures::SpawnVolume; vftable 0x00AFB824, 3 slots: scalar
// deleting destructor 0x0058C5A0 (SpawnVolume's), slot 1 folded return false
// 0x005C5E80, slot 2 Sample 0x0053E540 (its own). Members from Sample
// 0x0053E540: +4 and +8 are scaled by random factors (the floats at +4/+8 of a
// Sphere are its radius); +0x10..+0x18 is read as a vector (lea esi,[ecx+0x10];
// [esi], [esi+4], [esi+8]) and used to place the sample. The words at +0x0C and
// +0x1C are never read or written in the loader or in Sample: pad.
#include "SpawnVolume.h"

namespace GraphicsStructures
{
class SpawnVolumeCylinder : public SpawnVolume
{
  public:
    SpawnVolumeCylinder(float radius_, float height_, float x, float y, float z)
        : radius(radius_), height(height_), axisX(x), axisY(y), axisZ(z)
    {
    }
    virtual void Sample(Vector3 *outPosition, Vector3 *outNormal, bool within, bool invertNormals,
                        bool normalsAsDirection); // slot 2, 0x0053E540

    float radius;  // +0x04
    float height;  // +0x08
    char pad0C[4]; // +0x0C
    float axisX;   // +0x10
    float axisY;   // +0x14
    float axisZ;   // +0x18
    char pad1C[4]; // +0x1C
};
typedef char SpawnVolumeCylinder_size[sizeof(SpawnVolumeCylinder) == 0x20 ? 1 : -1];
} // namespace GraphicsStructures
