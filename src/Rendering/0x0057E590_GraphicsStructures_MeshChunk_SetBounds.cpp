#include <xmmintrin.h>

namespace Math {
class Sphere {
public:
    char pad0[0x30];
    Sphere& operator=(const Sphere& other);
};

class CollisionObject {
public:
    char pad0[0x140];
    void* operator=(void* source);
};
}

namespace GraphicsStructures {
class MeshChunk {
public:
    char pad0[0x60];
    Math::Sphere boundingSphere;   // +0x60
    Math::CollisionObject bounds;  // +0x90
    bool hasBounds;                // +0x1D0
    void SetBounds(const void* sphere, const void* aabb);
};
}

// FUNCTION: 0x0057E590
void GraphicsStructures::MeshChunk::SetBounds(const void* sphere, const void* aabb)
{
    hasBounds = true;
    boundingSphere = *(const Math::Sphere*)sphere;
    Math::CollisionObject* co = &bounds;
    co->operator=((void*)aabb);
    const __m128* src = (const __m128*)((const char*)aabb + 0x110);
    __m128* dst = (__m128*)((char*)co + 0x110);
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}
