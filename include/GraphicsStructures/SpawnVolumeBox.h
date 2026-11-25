#pragma once

#include "SpawnVolume.h"
#include <xmmintrin.h>
#define NEG(out, vv) (*(Vector3*)(out) = -*(vv))
#define CPY(out, vv) (*(Vector3*)(out) = *(vv))

class __declspec(align(16)) Vector3 {
public:
    float x, y, z;
    static Vector3* UnitX();
    static Vector3* UnitY();
    static Vector3* UnitZ();
    __forceinline Vector3& operator=(const Vector3& v) { *(__m128*)this = *(const __m128*)&v; return *this; }
    __forceinline Vector3 operator-() const {
        Vector3 v; v.x = -x; v.y = -y; v.z = -z; return v;
    }
};

namespace GraphicsStructures {
class SpawnVolumeBox : public GraphicsStructures::SpawnVolume {
public:
    virtual void Sample(Vector3* outPosition, Vector3* outNormal, bool within, bool invertNormals, bool normalsAsDirection);  // override slot 2, matched, 0x0053E790
    int pad4[3];
    float minX, minY, minZ, pad1c;
    float maxX, maxY, maxZ;
    float pad_002C;  // the allocation 0x00590A06 pushes 0x30: the min and max are 16-byte slots (stores at +0x10..0x18 and +0x20..0x28 only)
};
}

typedef char SpawnVolumeBox_size[sizeof(GraphicsStructures::SpawnVolumeBox) == 0x30 ? 1 : -1];

