#pragma once

#include <xmmintrin.h>
class Vector3;
namespace GraphicsStructures { class SpawnVolume { public: virtual ~SpawnVolume(); virtual void vf04(); virtual void Sample(Vector3*, Vector3*, bool, bool, bool) = 0; }; }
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
};
}

