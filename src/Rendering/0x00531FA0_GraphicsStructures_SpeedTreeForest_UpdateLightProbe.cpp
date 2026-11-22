#include <xmmintrin.h>
#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/ObjectNodeLightProbe.h"  // verified class header (tools/adopt.py)
// Keep the scene header's independent vector declaration separate from Matrix4x4f.h.
#define Vector4f SceneVector4f
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
#undef Vector4f

namespace Math {

}

namespace SpeedTree {
void __cdecl SetShaderMatrices(void* matrixA, void* matrixB, void* matrixC);
}

__declspec(align(16)) struct Vec4f {
    float x, y, z, w;
};

struct Mat {
    Vec4f r0, r1, r2, r3;
};

namespace Renderer {
class LightManagerDefault {
public:
    void ChooseForPoint(float* pos, float radius, void* out, int count);
    char pad0[0xd0];
    unsigned int lightsStamp;
};

class LightGroup {
public:
    void* SlotAt(unsigned int index);
    int unk0;
    int begin;
    int end;
};
}

class Stub {
public:
    void* GetDword_0x0();
};

namespace Graphics {
class IGraphicsDevice {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual Graphics::ISceneInstance* GetScene();
};
}

extern Graphics::IGraphicsDevice* g_graphics;

namespace GraphicsStructures {
class SpeedTreeForest {
public:
    void UpdateLightProbe();
    int pad0[0x120 / 4];
    int probePos[4];
    float probeRadius;
    int pad1[(0x140 - 0x134) / 4];
    int lightBuf[8];
    Renderer::LightGroup lightGroup;
    int pad2[(0x350 - 0x16c) / 4];
    unsigned int stamp350;
};
}

__forceinline int GetLightKind(GraphicsStructures::ILight* light)
{
    typedef int (__thiscall *LightKind)(GraphicsStructures::ILight*);
    return (*reinterpret_cast<LightKind**>(light))[4](light);
}

// FUNCTION: 0x00531FA0
void GraphicsStructures::SpeedTreeForest::UpdateLightProbe()
{
    Renderer::LightManagerDefault* mgr = (Renderer::LightManagerDefault*)g_graphics->GetScene()->GetManager(1);
    if (mgr != 0 && this->stamp350 != mgr->lightsStamp) {
        mgr->ChooseForPoint((float*)this->probePos, this->probeRadius, this->lightBuf, 8);
        Renderer::LightGroup* group = &this->lightGroup;
        int begin = group->begin;
        int count = begin == 0 ? 0 : (group->end - begin) >> 2;
        if (count != 0) {
            Stub* s = (Stub*)group->SlotAt(0);
            char* p = (char*)s->GetDword_0x0();
            GraphicsStructures::ObjectNodeLightProbe* node = *(GraphicsStructures::ObjectNodeLightProbe**)(p + 0x18);
            if (GetLightKind(reinterpret_cast<ILight*>(reinterpret_cast<char*>(node) + sizeof(ObjectNode))) == 3) {
                SpeedTree::SetShaderMatrices(node->GetIrradianceRed(), node->GetIrradianceGreen(), node->GetIrradianceBlue());
            }
        } else {
            Mat zero;
            Mat* z = (Mat*)Math::Matrix4x4f::GetZero();
            *(__m128*)&zero.r0 = *(__m128*)&z->r0;
            *(__m128*)&zero.r1 = *(__m128*)&z->r1;
            *(__m128*)&zero.r2 = *(__m128*)&z->r2;
            *(__m128*)&zero.r3 = *(__m128*)&z->r3;
            SpeedTree::SetShaderMatrices(&zero, &zero, &zero);
        }

        this->stamp350 = mgr->lightsStamp;
    }
}
