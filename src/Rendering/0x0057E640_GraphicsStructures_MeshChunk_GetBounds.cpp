#include <xmmintrin.h>

namespace Math {
class Sphere {
public:
    int pad0[0x30 / 4];
    Sphere& operator=(const Sphere& other);
};

class CollisionObject {
public:
    int pad0[0x140 / 4];
    void* operator=(void* source);
};
}

namespace GraphicsStructures {
class MeshChunk {
public:
    int pad0[0x60 / 4];
    Math::Sphere boundingSphere;   // +0x60
    Math::CollisionObject bounds;  // +0x90
    void GetBounds(void* outSphere, void* outBox);
};
}

// FUNCTION: 0x0057E640
void GraphicsStructures::MeshChunk::GetBounds(void* outSphere, void* outBox)
{
    ((Math::Sphere*)outSphere)->operator=(boundingSphere);
    Math::CollisionObject* b = &bounds;
    ((Math::CollisionObject*)outBox)->operator=(b);
    __m128* src = (__m128*)((char*)b + 0x110);
    __m128* dst = (__m128*)((char*)outBox + 0x110);
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}
