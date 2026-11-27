#include <xmmintrin.h>
#include "GraphicsStructures/SpeedTreeForest.h"
#include "GraphicsStructures/SpeedTreeInstance.h"
#include "GraphicsStructures/ObjectNodeLightProbe.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/GraphicsDriver.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Renderer/LightManagerDefault.h"
#include "Renderer/LightSlot.h"
#include "Math/Matrix4x4f.h"

namespace SpeedTree {
void __cdecl SetShaderMatrices(void* matrixA, void* matrixB, void* matrixC);
}

// The exe calls these out of line (empty 0x0086BEE0, folded across pointer element types).
template<> bool std::vector<GraphicsStructures::SpeedTreeInstance*>::empty() const;

extern Eclipse::IGraphicsInternal* g_graphics;
extern float g_cutoffFade;
extern ECBase::ECDynArray<GraphicsStructures::SpeedTreeInstance*> g_fadedTreeInstances;

namespace {
__declspec(align(16)) struct Vec4f {
    float x, y, z, w;
};

struct Mat {
    Vec4f r0, r1, r2, r3;
};

__forceinline int GetLightKind(GraphicsStructures::ILight* light)
{
    typedef int (__thiscall *LightKind)(GraphicsStructures::ILight*);
    return (*reinterpret_cast<LightKind**>(light))[4](light);
}

template<class T> __forceinline T* GetData(ECBase::ECDynArray<T>& a) { return a.size() ? &*a.begin() : 0; }
}

// Out-of-line bodies of SpeedTreeInstance's accessors: Cull's register use relies on them being in this unit.
__declspec(noinline) bool GraphicsStructures::SpeedTreeInstance::IsActive()
{
    return unk8;
}
__declspec(noinline) void GraphicsStructures::SpeedTreeInstance::SetVisible(bool visible)
{
    if (visible) {
        flags |= 2;
        return;
    }
    flags &= ~2u;
}

namespace GraphicsStructures {

// FUNCTION: 0x00531FA0
void SpeedTreeForest::UpdateLightProbe()
{
    Renderer::LightManagerDefault* mgr = (Renderer::LightManagerDefault*)g_graphics->GetCurrentScene()->GetManager(1);
    if (mgr != 0 && stamp350 != (unsigned int)mgr->lightsStamp) {
        mgr->ChooseForPoint((float*)&bounds.center, bounds.radius, &lightState, 8);
        Renderer::LightGroup* group = &lightState.probeGroup;
        int begin = (int)group->slots.RawFirst();
        int count = begin == 0 ? 0 : ((int)group->slots.RawLast() - begin) >> 2;
        if (count != 0) {
            char* p = (char*)group->SlotAt(0)->light.Get();
            ObjectNodeLightProbe* node = *(ObjectNodeLightProbe**)(p + 0x18);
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

        stamp350 = mgr->lightsStamp;
    }
}

// FUNCTION: 0x005320B0
unsigned int SpeedTreeForest::GetModelGroupCount()
{
    return modelGroups.InlineSize();
}

// FUNCTION: 0x005320D0
SpeedTreeForest::ModelGroup* SpeedTreeForest::GetModelGroupAt(unsigned index)
{
    if (index >= modelGroups.InlineSize()) return 0;
    return modelGroups[index];
}

// FUNCTION: 0x005328A0
bool SpeedTreeForest::HasNoInstances()
{
    unsigned int index = 0;
    unsigned int count = GetModelGroupCount();
    if (count > 0) {
        do {
            ModelGroup* g = GetModelGroupAt(index);
            if (g != 0) {
                if (!g->instances.empty())
                    return false;
            }
            index = index + 1;
            count = GetModelGroupCount();
        } while (index < count);
    }
    return true;
}

// FUNCTION: 0x00532C70
void SpeedTreeForest::FillStaticBillboards(void* vertices, void* indices)
{
    int total = 0;
    unsigned int index = 0;
    if (GetModelGroupCount() > 0) {
        do {
            ModelGroup* g = GetModelGroupAt(index);
            if (*(unsigned char*)((char*)g->model + 0xd58) == 0) {
                int n = g->instances.size();
                total += n;
            }
            ++index;
        } while (index < GetModelGroupCount());
    }
    unk30 = 0;
    if (total > 0) {
        unsigned short id = 0;
        unsigned int local8 = 0;
        if (GetModelGroupCount() > 0) {
            unsigned short* puVar6 = (unsigned short*)indices;
            void* out = vertices;
            do {
                ModelGroup* g = GetModelGroupAt(local8);
                if (*(unsigned char*)((char*)g->model + 0xd58) == 0) {
                    g->instances.GetRange((SpeedTreeInstance***)&indices, (SpeedTreeInstance***)&vertices);
                    if ((char*)indices < (char*)vertices) {
                        do {
                            unsigned short uVar5 = (unsigned short)(id + 2);
                            SpeedTreeInstance* inst = *(SpeedTreeInstance**)(void* volatile&)indices;
                            inst->BuildBillboardData(out, id);
                            *puVar6++ = id;
                            *puVar6++ = (unsigned short)(id + 1);
                            *puVar6++ = uVar5;
                            *puVar6++ = id;
                            *puVar6++ = uVar5;
                            *puVar6++ = uVar5 + 1;
                            *(float*)((char*)out + 0x1c) = 1.0f;
                            *(float*)((char*)out + 0x6c) = 1.0f;
                            *(float*)((char*)out + 0xbc) = 1.0f;
                            *(float*)((char*)out + 0x10c) = 1.0f;
                            unk30 = unk30 + 1;
                            indices = (char*)indices + 4;
                            id = id + 4;
                            out = (char*)out + 0x140;
                        } while ((char*)indices < (char*)vertices);
                    }
                }
                ++local8;
            } while (local8 < GetModelGroupCount());
        }
    }
}

// FUNCTION: 0x00535E60
void SpeedTreeForest::DeleteAllInstances()
{
    unsigned count = modelGroups.InlineSize();
    ECBase::ECDynArray<ModelGroup*>* vec = &modelGroups;
    unsigned i = 0;
    if (count > 0) {
        do {
            (*vec)[i]->instances.DeleteAll(false);
            ++i;
        } while (i < count);
    }
    vec->DeleteAll(false);
    lastGroup = 0;
}

// FUNCTION: 0x00536200
bool SpeedTreeForest::Cull(Renderer::ICuller* culler)
{
    float radius = bounds.radius;
    if (!culler->TestSphere((float*)&bounds.center, radius)) {
        return false;
    }

    unsigned outer = modelGroups.size();
    ModelGroup** groups = GetData(modelGroups);
    bool any = false;
    bool fade;
    if (!(g_cutoffFade < 1.0f) || unk2C != 0) fade = false;
    else fade = true;
    for (unsigned i = 0; i < outer; ++i) {
        ModelGroup* group = groups[i];
        unsigned inner = group->instances.size();
        SpeedTreeInstance** items = GetData(group->instances);
        groups[i]->anyVisible = 0;
        for (unsigned j = 0; j < inner; ++j) {
            if (items[j]->IsActive()) {
                const Math::Vector4f* center = (const Math::Vector4f*)&items[j]->sphereCenter;
                float r = items[j]->size;
                if (culler->TestSphere((float*)center, r)) {
                    SpeedTreeInstance* instance = items[j];
                    instance->SetVisible(true);
                    if (fade) {
                        g_fadedTreeInstances.Add(instance);
                    }
                    groups[i]->anyVisible = 1;
                    any = true;
                } else items[j]->SetVisible(false);
            }
        }
    }
    return any;
}

}
