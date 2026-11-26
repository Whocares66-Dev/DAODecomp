#include <xmmintrin.h>
#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include <new>
#include "GraphicsStructures/ObjectNodeAmbientLight.h"  // verified class header (tools/adopt.py)
#include "Math/Vector4f.h"

namespace Math {

}

class AtmosphereSky {
public:
    void SetDefaults(int preset);
    void Recompute(void* owner, float a, float b, float c, float d);
};

struct Vec3 { float x, y, z; };
struct __declspec(align(16)) Vec4 { float x, y, z, w; };

__forceinline float& SkyF(void* self, int off) { return *(float*)((char*)self + off); }

namespace D3DDriver {
class D3DGraphicsDevice {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual D3DGraphicsDevice* unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk50();
    virtual void unk51();
    virtual void unk52();
    virtual void unk53();
    virtual void unk54();
    virtual void unk55();
    virtual void unk56();
    virtual void unk57();
    virtual void unk58();
    virtual void unk59();
    virtual void unk60();
    virtual void unk61();
    virtual void unk62();
    virtual void unk63();
    virtual void unk64();
    virtual void unk65();
    virtual void unk66();
    virtual void unk67();
    virtual void unk68();
    virtual void unk69();
    virtual void unk70();
    virtual void unk71();
    virtual void unk72();
    virtual void unk73();
    virtual void unk74();
    virtual void unk75();
    virtual void unk76();
    virtual void unk77();
    virtual void unk78();
    virtual void unk79();
    virtual void unk80();
    virtual void unk81();
    virtual void unk82();
    virtual void unk83();
    virtual void unk84();
    virtual void unk85();
    virtual void* unk86(void* a, unsigned int b, unsigned int c, int d);
    virtual void UnlockBuffer(void* buffer);
};

class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDevice* Get();
};
}

namespace GraphicsStructures {
class FontGlyphBatch {
public:
    void LockVertexBuffer();
    void UnlockVertexBuffer();
    int pad0[0x24 / 4];
    void* unk24;
    int unk28;
    int unk2c;
    int pad1[(0x84c - 0x30) / 4];
    void* unk84c;
};
}

namespace GraphicsStructures {
class ObjectNodePointLightBlueprint : public GraphicsStructures::ObjectNodeBlueprint {
public:
    virtual ~ObjectNodePointLightBlueprint();
    virtual void GetMemoryFootprint(int* outBytes, int* outSecondBytes);
};
}

namespace GraphicsStructures {
void* __cdecl GetZeroVector4();
}

namespace Math {

}

namespace GraphicsStructures {
class GetZeroVector4 {
public:
    static float s_zero[4];
    static unsigned int s_guard;
};

class ObjectNodeLightProbeBlueprint {
public:
    int unk0[0x160 / 4];
    Math::Matrix4x4f irradianceRed;
    Math::Matrix4x4f irradianceGreen;
    Math::Matrix4x4f irradianceBlue;
    void ClearIrradiance();
};
}

namespace GraphicsStructures {
__forceinline static void EnsureZeroVector4()
{
    if ((GetZeroVector4::s_guard & 1) == 0) {
        GetZeroVector4::s_guard = GetZeroVector4::s_guard | 1;
        GetZeroVector4::s_zero[0] = 0.0f;
        GetZeroVector4::s_zero[1] = 0.0f;
        GetZeroVector4::s_zero[2] = 0.0f;
        GetZeroVector4::s_zero[3] = 0.0f;
    }
}
}

namespace GraphicsStructures {

class ParticleModel;

class ObjectNodeEmitterBlueprint {
public:
    int pad0[0x130 / 4];
    unsigned char flags130;
    int pad1[(0x2c0 - 0x134) / 4];
    ParticleModel* meshParticleModel;

    int GetNodeSize();
};

}

// From src/Rendering/0x0055C910_AtmosphereSky_SetDefaults.cpp
// FUNCTION: 0x0055C910
void AtmosphereSky::SetDefaults(int preset)
{
    SkyF(this, 0x30) = 1.0f;
    SkyF(this, 0x2c) = 1.0f;
    SkyF(this, 0x28) = 1.0f;
    SkyF(this, 0x34) = 2.0f;
    SkyF(this, 0x38) = 1.0f;
    SkyF(this, 0x3c) = 1.0f;
    SkyF(this, 0x40) = 1.0f;
    SkyF(this, 0x44) = 1.0f;
    SkyF(this, 0x48) = 1.0f;
    SkyF(this, 0x4c) = 1.0f;
    SkyF(this, 0x50) = -0.5f;
    SkyF(this, 0x70) = 1.0f;
    SkyF(this, 0x6c) = 1.0f;
    SkyF(this, 0x68) = 1.0f;
    SkyF(this, 0x54) = 1.0f;
    SkyF(this, 0x58) = 0.2f;
    SkyF(this, 0x5c) = -120.0f;
    SkyF(this, 0x60) = 2.0f;
    SkyF(this, 0x64) = 2.0f;
    SkyF(this, 0x08) = 1.0f;
    SkyF(this, 0x04) = 1.0f;
    SkyF(this, 0x00) = 1.0f;
    SkyF(this, 0x1c) = 0.0f;
    SkyF(this, 0x0c) = 0.0f;
    SkyF(this, 0x14) = 0.0f;
    SkyF(this, 0x10) = 1.0f;
    SkyF(this, 0x20) = 1.0f;
    SkyF(this, 0x18) = 1.0f;
    SkyF(this, 0x24) = 0.2f;

    __m128* id = (__m128*)Math::Matrix4x4f::GetIdentity();
    Vec4 up;
    _mm_store_ps((float*)((char*)this + 0x120), _mm_load_ps((float*)&id[0]));
    up.x = 0.0f;
    up.y = 1.0f;
    _mm_store_ps((float*)((char*)this + 0x130), _mm_load_ps((float*)&id[1]));
    up.z = 0.0f;
    _mm_store_ps((float*)((char*)this + 0x140), _mm_load_ps((float*)&id[2]));
    _mm_store_ps((float*)((char*)this + 0x150), _mm_load_ps((float*)&id[3]));
    *(Vec3*)((char*)this + 0x160) = *(Vec3*)&up;
    SkyF(this, 0x16c) = 1.0f;
    (*(volatile float*)((char*)this + 0x74)) = 10.0f;
    SkyF(this, 0x78) = 0.0f;
    SkyF(this, 0x78) = 0.0f;
    SkyF(this, 0x80) = 0.0f;
    SkyF(this, 0x7c) = 0.0f;

    switch (preset) {
    case 3:
        SkyF(this, 0x34) = 7.0f;
        SkyF(this, 0x40) = 20.0f;
        break;
    case 1:
        SkyF(this, 0x34) = 1.0f;
        break;
    case 0:
        SkyF(this, 0x4c) = 0.0f;
        break;
    case 2:
        SkyF(this, 0x34) = 7.0f;
        SkyF(this, 0x3c) = 2.0f;
        break;
    default:
        SkyF(this, 0x34) = 2.0f;
        break;
    }

    SkyF(this, 0x88) = 0.0f;
    *(int*)((char*)this + 0x84) = 1;
    Recompute(0, 0.0f, 1.0003000497817993f, 2.544999973274718e+25f, 0.0035000001080334187f);
    *(int*)((char*)this + 0x84) = 1;
}

// From src/Rendering/0x0055CB60_GraphicsStructures_FontGlyphBatch_LockVertexBuffer.cpp
// FUNCTION: 0x0055CB60
void GraphicsStructures::FontGlyphBatch::LockVertexBuffer()
{
    unk2c = 0;
    D3DDriver::D3DGraphicsDevice* dev = D3DDriver::D3DGraphicsDriverManager::Get();
    D3DDriver::D3DGraphicsDevice* d = dev->unk7();
    unk84c = d->unk86(unk24, 0, 0, 1);
}

// From src/Rendering/0x0055F1E0_GraphicsStructures_ObjectNodePointLightBlueprint_GetMemoryFootprint.cpp
// FUNCTION: 0x0055F1E0
void GraphicsStructures::ObjectNodePointLightBlueprint::GetMemoryFootprint(int* outBytes, int* outSecondBytes)
{
    int* p1 = outBytes;
    int* p2 = outSecondBytes;
    *p1 = 0;
    *p2 = 0;
    *p1 += 0x160;
    ObjectNodeBlueprint::GetMemoryFootprint((int*)&outBytes, (int*)&outSecondBytes);
    *p1 += (int)outBytes;
    *p2 += (int)outSecondBytes;
}

// From src/Rendering/0x0055F280_GraphicsStructures_ObjectNodeAmbientLightBlueprint_ConstructNode.cpp
// FUNCTION: 0x0055F280
void* __cdecl GraphicsStructures::ObjectNodeAmbientLightBlueprint::ConstructNode(void* memory, void* owner, void* blueprint)
{
    return new (memory) ObjectNodeAmbientLight((Object*)owner, (ObjectNodeBlueprint*)blueprint);
}

// From src/Rendering/0x0055F340_GraphicsStructures_GetZeroVector4.cpp
// FUNCTION: 0x0055F340
void* __cdecl GraphicsStructures::GetZeroVector4(void)
{
    static Math::Vector4f s_zero(0.0f, 0.0f, 0.0f, 0.0f);
    return &s_zero;
}

// From src/Rendering/0x0055F460_GraphicsStructures_ObjectNodeLightProbeBlueprint_ClearIrradiance.cpp
// FUNCTION: 0x0055F460
void GraphicsStructures::ObjectNodeLightProbeBlueprint::ClearIrradiance()
{
    EnsureZeroVector4();
    irradianceRed.SetRow(0, GetZeroVector4::s_zero);
    EnsureZeroVector4();
    irradianceRed.SetRow(1, GetZeroVector4::s_zero);
    EnsureZeroVector4();
    irradianceRed.SetRow(2, GetZeroVector4::s_zero);
    EnsureZeroVector4();
    irradianceRed.SetRow(3, GetZeroVector4::s_zero);
    EnsureZeroVector4();
    irradianceGreen.SetRow(0, GetZeroVector4::s_zero);
    EnsureZeroVector4();
    irradianceGreen.SetRow(1, GetZeroVector4::s_zero);
    EnsureZeroVector4();
    irradianceGreen.SetRow(2, GetZeroVector4::s_zero);
    EnsureZeroVector4();
    irradianceGreen.SetRow(3, GetZeroVector4::s_zero);
    EnsureZeroVector4();
    irradianceBlue.SetRow(0, GetZeroVector4::s_zero);
    EnsureZeroVector4();
    irradianceBlue.SetRow(1, GetZeroVector4::s_zero);
    EnsureZeroVector4();
    irradianceBlue.SetRow(2, GetZeroVector4::s_zero);
    EnsureZeroVector4();
    irradianceBlue.SetRow(3, GetZeroVector4::s_zero);
}

// From src/Rendering/0x0055FFE0_GraphicsStructures_ObjectNodeEmitterBlueprint_GetNodeSize.cpp
// FUNCTION: 0x0055FFE0
int GraphicsStructures::ObjectNodeEmitterBlueprint::GetNodeSize()
{
    if (!meshParticleModel) {
        unsigned int size;
        if (flags130 & 1) {
            if (flags130 & 32) size = 0xa60;
            else size = 0xa40;
        } else {
            if (flags130 & 32) size = 0xa60;
            else size = 0xa40;
        }
        return size / 2;
    }
    return (flags130 & 1) ? 0 : 0x570;
}
