#include "GraphicsStructures/SpeedTreeForest.h"
#include <intrin.h>
#include "GraphicsStructures/SpeedTreeInstance.h"
#include <xmmintrin.h>
#include "Graphics/GraphicsDriver.h"
#include <vector>

template <> void std::vector<unsigned int>::push_back(const unsigned int&);

extern __m128 g_speedTreeCameraPosition;

namespace Graphics {
void* __cdecl GetCurrentDriver();
}


class VirtualSink
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02(int count);
};

template <>
std::vector<GraphicsStructures::SpeedTreeInstance*>::iterator
std::vector<GraphicsStructures::SpeedTreeInstance*>::begin();

__declspec(noinline) bool GraphicsStructures::SpeedTreeInstance::IsVisible()
{
    return visible;
}

__declspec(noinline) bool GraphicsStructures::SpeedTreeModel::IsEnabled() const
{
    unsigned char r = (unsigned char)(flags >> 0x1a);
    r = ~r;
    r = r & 1;
    return r;
}

extern float g_cutoffFade;

using namespace GraphicsStructures;

__forceinline SpeedTreeForest::ModelGroup** getModels(ECBase::ECDynArray<SpeedTreeForest::ModelGroup*>& a)
{
    if (a.size())
        return &*a.begin();
    return 0;
}

struct SpeedTreeCuller {
    virtual void vf00(int camera);
    virtual void vf04();
};

extern int g_speedTreeCamera;

extern unsigned char g_shadowPartitionActive;

// From src/Rendering/0x0052CFD0_GraphicsStructures_SpeedTreeForest_GetWorldBoundingSphere.cpp
// FUNCTION: 0x0052CFD0
unsigned char GraphicsStructures::SpeedTreeForest::GetWorldBoundingSphere(Math::Sphere* sphere)
{
    sphere->operator=(this->bounds);
    return true;
}

// From src/Rendering/0x0052E520_GraphicsStructures_SpeedTreeForest_UpdateCameraMoved.cpp
// FUNCTION: 0x0052E520
void GraphicsStructures::SpeedTreeForest::UpdateCameraMoved()
{
    unsigned int flags = this->drawFlags;
    if ((flags & 0x10000) != 0) {
        this->drawFlags = flags | 1;
        return;
    }
    __m128 d = _mm_sub_ps(g_speedTreeCameraPosition, this->cameraPos);
    this->drawFlags = flags & 0xfffffffe;
    float dist = (d.m128_f32[0] * d.m128_f32[0] + d.m128_f32[1] * d.m128_f32[1]) + d.m128_f32[2] * d.m128_f32[2];
    if (dist > 0.001f) {
        this->drawFlags |= 1;
    }
    this->cameraPos = g_speedTreeCameraPosition;
}

// From src/Rendering/0x00533050_GraphicsStructures_SpeedTreeForest_GetName.cpp
// FUNCTION: 0x00533050
void* GraphicsStructures::SpeedTreeForest::GetName()
{
    return &name;
}

// From src/Rendering/0x00533080_GraphicsStructures_SpeedTreeForest_SetStaticBillboards.cpp
// FUNCTION: 0x00533080
void GraphicsStructures::SpeedTreeForest::SetStaticBillboards(bool enable)
{
    if (this->sink != 0) {
        if (this->unk34 != enable) {
            this->unk34 = enable;
            if (enable) {
                Graphics::GraphicsDriver* drv = (Graphics::GraphicsDriver*)Graphics::GetCurrentDriver();
                void* indices = drv->LockBuffer(this->unk5E4, 0, 0, 1);
                void* vertices = drv->LockBuffer(this->unk5E0, 0, 0, 1);
                this->FillStaticBillboards(vertices, indices);
                drv->UnlockBuffer(this->unk5E0);
                drv->UnlockBuffer(this->unk5E4);
                ((VirtualSink*)this->sink)->vf02(this->unk30 * 6);
            }
        }
    }
}

// From src/Rendering/0x00533140_GraphicsStructures_SpeedTreeForest_DrawModelGroup.cpp
// FUNCTION: 0x00533140
void GraphicsStructures::SpeedTreeForest::DrawModelGroup(void* context, ModelGroup* group, int kind)
{
    if (group != 0 && static_cast<SpeedTreeModel*>(group->model)->IsEnabled()) {
        unsigned count = group->pendingInstances.InlineSize();
        typedef SpeedTreeInstance** (std::vector<SpeedTreeInstance*>::*FirstFn)();
        std::vector<SpeedTreeInstance*>& list = group->pendingInstances;
        SpeedTreeInstance** base = (list
            .*reinterpret_cast<FirstFn>(
                static_cast<std::vector<SpeedTreeInstance*>::iterator (std::vector<SpeedTreeInstance*>::*)()>(
                    &std::vector<SpeedTreeInstance*>::begin)))();
        if (static_cast<SpeedTreeModel*>(group->model)->SelectKind(kind)) {
            unsigned i = 0;
            if (count > 0) {
                do {
                    SpeedTreeInstance* inst = base[i];
                    if (inst->IsVisible())
                        static_cast<SpeedTreeModel*>(group->model)->DrawInstance(inst, context);
                    ++i;
                } while (i < count);
            }
        }
    }
}

// From src/Rendering/0x005333D0_GraphicsStructures_SpeedTreeForest_DrawModels.cpp
// FUNCTION: 0x005333D0
void GraphicsStructures::SpeedTreeForest::DrawModels(void* context)
{
    UpdateLightProbe();
    if (!(g_cutoffFade < 1.0f && unk2C == 0)) {
        unsigned int i;
        unsigned int count = modelGroups.size();
        ModelGroup** p = getModels(modelGroups);
        for (i = 0; i < count; ++i) {
            if (p[i]->anyVisible)
                DrawModelGroup(context, p[i], 4);
        }
        for (i = 0; i < count; ++i) {
            if (p[i]->anyVisible)
                DrawModelGroup(context, p[i], 8);
        }
        for (i = 0; i < count; ++i) {
            if (p[i]->anyVisible)
                DrawModelGroup(context, p[i], 2);
        }
        for (i = 0; i < count; ++i) {
            if (p[i]->anyVisible)
                DrawModelGroup(context, p[i], 1);
        }
    }
    DrawBillboards(context, true);
}

// FUNCTION: 0x00536430
void GraphicsStructures::SpeedTreeForest::UpdateVisibility()
{
    static SpeedTreeCuller* s_shadowCuller;
    int camera = g_speedTreeCamera;
    this->drawFlags &= ~4u;
    unsigned int flags = this->drawFlags;
    if (camera != 0) {
        SpeedTreeCuller* c = (SpeedTreeCuller *)(this->culler);
        if (g_shadowPartitionActive != 0)
            c = s_shadowCuller;
        if (c != 0 && (flags & 2) == 0) {
            c->vf00(camera);
            if (this->Cull((Renderer::ICuller *)(c)))
                this->drawFlags |= 4;
            this->culler->vf04();
            return;
        }
        this->drawFlags = flags | 4;
    }
}

// From src/Rendering/0x005370A0_GraphicsStructures_SpeedTreeForest_AddInstance.cpp
// FUNCTION: 0x005370A0
void GraphicsStructures::SpeedTreeForest::AddInstance(GraphicsStructures::SpeedTreeInstance* __restrict instance)
{
    const unsigned int* __restrict value = (const unsigned int*)&instance;
    void* p = instance;
    if (p) {
        GrowBoundsByInstance(static_cast<GraphicsStructures::SpeedTreeInstance*>(p));
        p = static_cast<GraphicsStructures::SpeedTreeInstance*>(p)->model;
        ModelGroup* group = GetModelGroup(static_cast<SpeedTreeModel*>(p));

        reinterpret_cast<std::vector<unsigned int>&>(group->instances).push_back(*value);
        _ReadWriteBarrier();
    }
}
