#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
    Vector4f() : x(0.0f), y(0.0f), z(0.0f) {}
};
}

namespace GraphicsStructures {
extern unsigned int ParticleRandomSeedSpread;

class SpriteParticle {
public:
    int pad0[4];
    Math::Vector4f velocity;
    int pad20[8];
    Math::Vector4f axisA;
    Math::Vector4f axisB;
    Math::Vector4f normal;
    void ApplyMovementSpread(void* params, void* unused, float dt) __restrict;
};
}

struct __declspec(align(16)) Vector3 { float x,y,z,w; static Vector3* RotateAboutAxis(Vector3*, const Vector3*, const Vector3*, float); };

namespace GraphicsStructures {
class ObjectNodeMesh {
public:
    ObjectNodeMesh(void* owner, void* blueprint);
    ~ObjectNodeMesh();
    static void* __cdecl Construct(void* where, void* owner, void* blueprint);
};
}

inline void* operator new(unsigned, void* p) { return p; }
inline void operator delete(void*, void*) {}

// 0x00413660
void * __cdecl memset(void*dst, int value, size_t count);

namespace GraphicsStructures {
class ByteBuffer {
public:
    ByteBuffer(size_t size = 0);
    ~ByteBuffer();
    int unk0;
    int unk4;
};
}

using namespace GraphicsStructures;

namespace GraphicsStructures {

class ObjectNodeBlueprint {
public:
    int pad0[0x124 / 4];
    void CollectResourceFootprint(void* collector);
};

class Obj {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void Unk2(void* collector);
    virtual void vslot3();
    virtual void vslot4();
    virtual void Unk5(void* collector);
};

class Stub {
public:
    int unk0;
    Obj* GetDword_0x0();
};

class ObjectNodeMeshBlueprint : public ObjectNodeBlueprint {
public:
    int pad1[(0x174 - 0x124) / 4];
    Stub unk174;
    int gap178;
    Stub unk17C;
    int gap180;
    Stub unk184;
    int gap188;
    Stub unk18C;
    int gap190;
    Stub unk194;
    int gap198;
    Obj* unk19C;
    Obj* unk1A0;
    void CollectResourceFootprint(void* collector);
};

}

namespace GraphicsStructures {

// From src/Rendering/0x0057C340_GraphicsStructures_SpriteParticle_ApplyMovementSpread.cpp
// FUNCTION: 0x0057C340
void GraphicsStructures::SpriteParticle::ApplyMovementSpread(void* params, void* unused, float dt)
{
    unsigned int seed = ParticleRandomSeedSpread * 0x343fd + 0x269ec3;
    int r = (int)((seed >> 16) & 0x7fff);
    ParticleRandomSeedSpread = seed;
    float rnd = (float)((double)r * 3.0518509447574615e-05);
    float prod = *(float*)((char*)params + 0x4c) * dt;
    if (rnd <= prod) {
    Math::Vector4f axis;
    Math::Vector4f axisB;
    switch (*(int*)((char*)params + 4)) {
    case 0:
    case 1:
    case 2:
        *(__m128*)&axis = *(__m128*)&this->axisA;
        *(__m128*)&axisB = *(__m128*)&this->axisB;
        break;
    case 3:
    case 4:
        *(__m128*)&axis = *(__m128*)&this->normal;
        *(__m128*)&axisB = *(__m128*)&this->axisB;
        break;
    }
    if (*(float*)((char*)params + 0x44) != 0.0f) {
        seed = seed * 0x343fd + 0x269ec3;
        ParticleRandomSeedSpread = seed;
        float t = (float)((double)(int)((seed >> 16) & 0x7fff) * 6.103701889514923e-05 - 1.0);
        float angle = t * *(float*)((char*)params + 0x44);
        Vector3 out;
        Vector3* res = Vector3::RotateAboutAxis(&out, (Vector3*)&this->velocity, (Vector3*)&axis, angle);
        *(__m128*)&this->velocity = *(__m128*)res;
    }
    if (*(float*)((char*)params + 0x48) != 0.0f) {
        unsigned int s = ParticleRandomSeedSpread * 0x343fd + 0x269ec3;
        ParticleRandomSeedSpread = s;
        float t = (float)((double)(int)((s >> 16) & 0x7fff) * 6.103701889514923e-05 - 1.0);
        float angle = t * *(float*)((char*)params + 0x48);
        Vector3 out;
        Vector3* res = Vector3::RotateAboutAxis(&out, (Vector3*)&this->velocity, (Vector3*)&axisB, angle);
        *(__m128*)&this->velocity = *(__m128*)res;
    }
    }
}

// From src/Rendering/0x0057CB20_GraphicsStructures_ObjectNodeMesh_Construct.cpp
// FUNCTION: 0x0057CB20
void* __cdecl GraphicsStructures::ObjectNodeMesh::Construct(void* where, void* owner, void* blueprint)
{
    return new (where) ObjectNodeMesh(owner, blueprint);
}

// From src/Rendering/0x0057CBE0_GraphicsStructures_ByteBuffer_ByteBuffer.cpp
// FUNCTION: 0x0057CBE0
ByteBuffer::ByteBuffer(size_t size)
{
    unk0 = 0;
    unk4 = (int)size;
    if (size > 0) {
        void* p = ::operator new(size);
        if (p != 0) {
            memset(p, 0, size);
        } else {
            p = 0;
        }
        unk0 = (int)p;
    }
}

// From src/Rendering/0x0057CC70_GraphicsStructures_ObjectNodeMeshBlueprint_CollectResourceFootprint.cpp
// FUNCTION: 0x0057CC70
void GraphicsStructures::ObjectNodeMeshBlueprint::CollectResourceFootprint(void* collector)
{
    ObjectNodeBlueprint::CollectResourceFootprint(collector);
    if (unk174.unk0 != 0) {
        unk174.GetDword_0x0()->Unk2(collector);
    }
    if (unk17C.unk0 != 0) {
        unk17C.GetDword_0x0()->Unk2(collector);
    }
    if (unk184.unk0 != 0) {
        unk184.GetDword_0x0()->Unk2(collector);
    }
    if (unk18C.unk0 != 0) {
        unk18C.GetDword_0x0()->Unk2(collector);
    }
    if (unk194.unk0 != 0) {
        unk194.GetDword_0x0()->Unk2(collector);
    }
    if (unk19C != 0) {
        unk19C->Unk5(collector);
    }
    if (unk1A0 != 0) {
        unk1A0->Unk5(collector);
    }
}

// From src/Rendering/0x0057F4C0_GraphicsStructures_ParseFloatList.cpp
// FUNCTION: 0x0057F4C0
int __cdecl ParseFloatList(const wchar_t* text, float* out, int stride)
{
    float* cur = out;
    int count;
    wchar_t buf[128];
    const wchar_t* walk = text;
    const wchar_t* src = text;
    bool inNum = false;
    buf[0] = 0;
    memset(buf + 1, 0, 254);
    wchar_t c = *text;
    count = 0;
    while (c) {
        bool isNum = (c >= L'0' && c <= L'9') || c == L'-' || c == L'+' || c == L'.' || c == L'e' || c == L'E';
        if (isNum) {
            if (!inNum) {
                inNum = true;
                src = walk;
            }
        }
        if ((!isNum && inNum) || (isNum && !walk[1])) {
            int n = walk - src;
            if (n >= 127) n = 127;
            memcpy(buf, src, n * 2);
            buf[n] = 0;
            double d = _wtof(buf);
            *cur = (float)d;
            ++count;
            ++cur;
            inNum = false;
        }
        c = *++walk;
    }
    int rem = count % stride;
    if (rem > 0) { wprintf(L"Incorrect num of floats in input buffer!"); cur -= rem; }
    return (char*)cur - (char*)out;
}
}
