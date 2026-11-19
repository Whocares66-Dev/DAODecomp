#include <xmmintrin.h>

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Matrix44 {
    float m[4][4];
};

class IRenderable {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual Matrix44* GetTransform();
};

namespace Renderer {
class SODistanceSort {
public:
    static float __cdecl DistanceSquaredToEye(void* object);
    static Vector3 s_eyePosition;
};
}

// FUNCTION: 0x0046F470
float __cdecl Renderer::SODistanceSort::DistanceSquaredToEye(void* object)
{
    IRenderable* r = (IRenderable*)object;
    Matrix44* t = r->GetTransform();
    __declspec(align(16)) Vector3 pos;
    pos.x = t->m[0][3];
    pos.y = t->m[1][3];
    pos.z = t->m[2][3];
    float dx = s_eyePosition.x - pos.x;
    float dy = s_eyePosition.y - pos.y;
    float dz = s_eyePosition.z - pos.z;
    float dist = dx * dx + dy * dy + dz * dz;
    return dist;
}
