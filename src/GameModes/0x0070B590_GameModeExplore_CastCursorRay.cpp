// Candidate for 0x0070B590 GameModeExplore::CastCursorRay.
#include <stdlib.h>
#include <xmmintrin.h>

__declspec(align(16)) class Vector3 {
public:
    float x, y, z, w;
    static __forceinline float* UnitX();
    static Vector3* Normalized(Vector3* __restrict out, const Vector3* v);
};

namespace Math {
__declspec(align(16)) struct Vector4f {
    union {
        __m128 v;
        struct { float x, y, z, w; };
    };
    Vector4f() { x = 0; y = 0; z = 0; }
};

}

struct IntPair { int x; int y; };

enum InputId { INPUT_CURSOR = 0x2b };

class Input {
public:
    static Input* Get();
    IntPair AxisPair(const InputId& key);
};

namespace Graphics {
class ICamera {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16();
    virtual void UnprojectScreenPoint(int x, int y, Math::Vector4f& from, Math::Vector4f& to);
};

class ISceneInstance {
public:
    ICamera* GetCamera();
};

}
namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8();
    virtual Graphics::ISceneInstance* GetCurrentScene();
};

}
namespace world { struct Hit { int unk0[12]; }; }
class World {
public:
    int Raycast(world::Hit* hits, int max, Math::Vector4f* from, Math::Vector4f* dir, int mask, bool a, int b);
    static int CompareHitsByCameraDistance(const void* a, const void* b);
};

class ClientExoApp {
public:
    char pad0[0x10c];
    World* world;
};

extern Eclipse::IGraphicsInternal* g_graphics;
extern ClientExoApp* g_clientExoApp;

class GameModeExplore {
public:
    char pad0[0xe0];
    world::Hit hits[32];
    int hitCount;
    void CastCursorRay();
};


#include <math.h>
__forceinline float* Vector3::UnitX()
{
    static Vector3 s_vector;
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_vector.x = 1.0f;
        s_vector.y = 0.0f;
        s_vector.z = 0.0f;
    }
    return &s_vector.x;
}

// The visible x87 body lets VC8 preserve the original XMM load scheduling.
// Kept out of line, as in the executable.
__declspec(noinline) Vector3* Vector3::Normalized(Vector3* __restrict out, const Vector3* v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (lenSq <= 0.000001f) {
        float* u = Vector3::UnitX();
        out->x = u[0];
        out->y = u[1];
        out->z = u[2];
        return out;
    }
    float len = (float)sqrt((double)lenSq);
    float r = 1.0f / len;
    out->x = v->x * r;
    out->y = v->y * r;
    out->z = v->z * r;
    return out;
}

// FUNCTION: 0x0070B590
void GameModeExplore::CastCursorRay()
{
    hitCount = 0;
    World* world = g_clientExoApp->world;
    IntPair pos = Input::Get()->AxisPair(INPUT_CURSOR);
    if (pos.x <= -1 || pos.y <= -1) {
        hitCount = 0;
        return;
    }
    Graphics::ISceneInstance* s = g_graphics->GetCurrentScene();
    Graphics::ICamera* p = s->GetCamera();
    if (p != 0) {
        Vector3 dir;
        Math::Vector4f from;
        Math::Vector4f to;
        p->UnprojectScreenPoint(pos.x, pos.y, from, to);
        *(__m128*)&dir = _mm_sub_ps(to.v, from.v);
        Vector3 norm;
        *(__m128*)&dir = *(__m128*)Vector3::Normalized(&norm, &dir);
        int n = world->Raycast(hits, 0x20, &from, (Math::Vector4f*)&dir, 0x2607, true, 0);
        hitCount = n;
        qsort(hits, n, 0x30, World::CompareHitsByCameraDistance);
    }
}
