#pragma once

#include "SpawnVolume.h"
#include "Math/Vector3.h"

namespace GraphicsStructures
{
class SpawnVolumeBox : public GraphicsStructures::SpawnVolume
{
  public:
    SpawnVolumeBox()
    {
    }
    SpawnVolumeBox(float x0, float y0, float z0, float x1, float y1, float z1)
        : minX(x0), minY(y0), minZ(z0), maxX(x1), maxY(y1), maxZ(z1)
    {
    }
    virtual void Sample(Vector3 *outPosition, Vector3 *outNormal, bool within, bool invertNormals,
                        bool normalsAsDirection); // override slot 2, matched, 0x0053E790
    int pad4[3];
    float minX, minY, minZ, pad1c;
    float maxX, maxY, maxZ;
    float pad_002C; // the allocation 0x00590A06 pushes 0x30: the min and max are
                    // 16-byte slots (stores at +0x10..0x18 and +0x20..0x28 only)
};
} // namespace GraphicsStructures

typedef char SpawnVolumeBox_size[sizeof(GraphicsStructures::SpawnVolumeBox) == 0x30 ? 1 : -1];
