// Keep each header's private support declarations separate.
#define NOMINMAX
#include <windows.h>
#include <xmmintrin.h>
#include <new>
#include "ECBase/ECString.h"
#include <vector>
#include "Graphics/MaterialStateOverride.h"
#include "EC/ChunkTile.h"
#include "EC/CExteriorChunk.h"
#include "Graphics/ISceneInstance.h"
#include "Multithreading/ThreadManager.h"
#undef far

namespace ECMemory
{
unsigned int __cdecl GetCurrentPoolId();
}

namespace Graphics
{
bool __cdecl SetMaterialOpacity(MaterialStateOverride *self, int id, float opacity);
}

namespace Graphics
{
class IRenderableNode
{
  public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual MaterialObjectInstance *GetMaterialInstance();
    virtual int GetKind();
    int pad0[8];
    unsigned int flags; // 0x24
    void SyncUmbraProperties(unsigned int oldFlags);
};
} // namespace Graphics

namespace EC
{
__forceinline void ReleaseModel(DetailModel *p)
{
    if (p != 0)
    {
        p->vslot0(1);
    }
}
} // namespace EC

namespace EC
{
__forceinline float Sq(float x)
{
    return x * x;
}
} // namespace EC

namespace EC
{
__forceinline float LenSq(V4 &d)
{
    return (d.y * d.y + d.x * d.x) + d.z * d.z;
}
} // namespace EC

static volatile int dummyCounter;

__declspec(noinline) EC::TileFade::TileFade()
{
    dummyCounter = dummyCounter + 1;
}

// FUNCTION: 0x005CBCF0
EC::TileFade::~TileFade() throw()
{
    End();
}

// From src/World/0x005CBD00_EC_ChunkTile_SetBounds.cpp
namespace EC
{
// FUNCTION: 0x005CBD00
void ChunkTile::SetBounds(const void *sphere, float radius)
{
    __m128 s = *(const __m128 *)sphere;
    _mm_store_ps((float *)&boundsSphere, s);
    unk2A0 = radius;
    unk2A4 = radius * radius;
    double mid = radius / 0.7770000100135803;
    if (mid < 80.0)
    {
        mid = 80.0;
    }
    unk2A8 = (float)mid;
    float t = (float)(radius / 0.5770000219345093);
    float v = (t > 15.0) ? 15.0f : t;
    unk2AC = v * v;
    double w = radius * 0.10000000149011612;
    if (10.0 < w)
    {
        w = 10.0;
    }
    unk2B0 = (float)w;
    double far = radius / 0.05240999907255173;
    double farD = (far < 160.0) ? 160.0 : far;
    unk2B4 = (float)farD;
}

} // namespace EC

// From src/World/0x005CC600_EC_ChunkTile_ReplaceModelResource.cpp
namespace EC
{
// FUNCTION: 0x005CC600
void __cdecl ChunkTile::ReplaceModelResource(void *model, void *detailRecord)
{
    char *rec = (char *)detailRecord;
    if (*(int *)(rec + 0xc4) != 0)
    {
        GraphicsStructures::GraphicsStructuresManager *mgr = GraphicsStructures::GraphicsStructuresManager::Get();
        void **slot = (void **)(*(char **)mgr + 0x38);
        ((void(__thiscall *)(void *, void *, void *, int, unsigned int))(*slot))(
            mgr, model, rec + 0xb0, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId());
    }
}

} // namespace EC

// From src/World/0x005CC770_EC_ChunkTile_RemoveOtherDetailModels.cpp
namespace EC
{
// FUNCTION: 0x005CC770
void ChunkTile::RemoveOtherDetailModels(void *layout)
{
    char *lay = (char *)layout;
    int level = 0;
    DetailModel **slot = detail;
    for (; level < 2; ++level)
    {
        if (level != unk2BC && *slot != 0)
        {
            Graphics::ISceneInstance *scene = *(Graphics::ISceneInstance **)(lay + 0x4e0);
            scene->RemoveObject(*slot, 0);
            if (*slot != 0)
            {
                (*slot)->vslot0(1);
            }
            *slot = 0;
            unk288->ReleaseDetailRef(level);
        }
        ++slot;
    }
}

} // namespace EC

// From src/World/0x005CC7D0_EC_ChunkTile_SetModelOpacity.cpp
static __forceinline unsigned *NodeAt(ECBase::ECDynArray<unsigned int> *nodes, unsigned i)
{
    if (i < nodes->InlineSize())
        return &nodes->CheckedAt(i);
    return &ECBase::ECDynArray<unsigned int>::s_default;
}
namespace EC
{
// FUNCTION: 0x005CC7D0
void ChunkTile::SetModelOpacity(void *model, float opacity, bool depthBias)
{
    if (model == 0)
    {
        return;
    }
    ECBase::ECDynArray<unsigned int> *nodes = ((ECBase::ECDynArray<unsigned int> * (__thiscall *)(void *))(
        *(void ***)((char *)model - 4))[1])((char *)model - 4);
    float bias;
    if (depthBias)
        bias = -9.999999747378752e-06f;
    else
        bias = 0.0f;
    float difference = (float)(opacity - 1.0);
    float distance = fabsf(difference);
    if (!(distance < 0.001f))
    {
        // The model argument is dead; reuse its slot for the counter spilled across
        // material calls.
        unsigned &index = *(unsigned *)&model;
        index = 0;
        if (nodes->size() > 0)
        {
            do
            {
                Graphics::IRenderableNode *node = (Graphics::IRenderableNode *)*NodeAt(nodes, index);
                Graphics::MaterialObjectInstance *mi = node->GetMaterialInstance();
                if (mi != 0 && node->GetKind() == 1)
                {
                    mi = node->GetMaterialInstance();
                    Graphics::MaterialStateOverride *mso = (Graphics::MaterialStateOverride *)((char *)mi + 0xb4);
                    if (!((bool(__thiscall *)(Graphics::MaterialStateOverride *, int,
                                              float))Graphics::SetMaterialOpacity)(mso, 5, opacity))
                    {
                        if (!mso->IsIdle())
                        {
                            goto next;
                        }
                        mso->Reset(5);
                        mso->AddState(0xb, 1);
                        mso->AddState(0x2e, *(int *)&bias);
                        mso->AddState(5, 0xc);
                        mso->AddState(6, 0xd);
                        mso->AddState(0, 1);
                        mso->AddState(3, 0);
                        ((bool(__thiscall *)(Graphics::MaterialStateOverride *, int,
                                             float))Graphics::SetMaterialOpacity)(mso, 5, opacity);
                    }
                    unsigned int f = node->flags;
                    node->flags = f | 0x20;
                    if ((f | 0x20) != f)
                    {
                        node->SyncUmbraProperties(f);
                    }
                }
            next:
                // Reload the spilled counter after the calls, allowing ESI to hold the
                // override.
                index = *(volatile unsigned *)&model + 1;
                if (index >= nodes->size())
                {
                    return;
                }
            } while (true);
        }
    }
    else
    {
        unsigned int i = 0;
        if (nodes->size() > 0)
        {
            do
            {
                Graphics::IRenderableNode *node = (Graphics::IRenderableNode *)*NodeAt(nodes, i);
                Graphics::MaterialObjectInstance *mi = node->GetMaterialInstance();
                if (mi != 0 && node->GetKind() == 1)
                {
                    mi = node->GetMaterialInstance();
                    Graphics::MaterialStateOverride *mso = (Graphics::MaterialStateOverride *)((char *)mi + 0xb4);
                    if (mso->mode == 5)
                    {
                        mso->End();
                    }
                    unsigned int f = node->flags;
                    node->flags = f & 0xffffffdf;
                    if ((f & 0xffffffdf) != f)
                    {
                        node->SyncUmbraProperties(f);
                    }
                }
                i = i + 1;
            } while (i < nodes->size());
        }
    }
}

} // namespace EC

// From src/World/0x005CC9E0_EC_ChunkTile_PlaceModel.cpp
namespace EC
{
// FUNCTION: 0x005CC9E0
void ChunkTile::PlaceModel(DetailModel *model, void *layout, bool flag)
{
    if (detail[unk2BC] != 0 && detail[unk2BC] != model)
    {
        ReleaseModel(detail[unk2BC]);
        detail[unk2BC] = 0;
    }
    detail[unk2BC] = model;
    if (model != 0)
    {
        detail[unk2BC] = model;
        model->vslot37(unk288);
        Graphics::ISceneInstance *scene = *(Graphics::ISceneInstance **)((char *)layout + 0x4e0);
        if (!model->vslot17(scene))
        {
            scene->PlaceModelObject((Graphics::IBaseObject *)model, unk288, (char *)this + unk2BC * 0x140);
        }
        SetModelOpacity(model, 0.0f, false);
        if (model->vslot41() & 0x400)
        {
            float d = *(float *)((char *)layout + 0xb0);
            float b = (float)(d + 70.0);
            double a = d * 1.100000023841858;
            unk2A8 = (float)(a < b ? b : a);
            volatile float rounded = d;
            float r = *(float *)&rounded;
            unk2AC = r * r;
        }
    }
    else
    {
        unk288->ReleaseDetailRef(unk2BC);
    }
    if (flag == 1 && unk2B8 != -1)
    {
        float v = fade.Begin();
        sine.from = 0.0f;
        sine.to = 1.0f;
        sine.duration = v;
        sine.elapsed = 0.0f;
        if (v > 0.0f)
        {
            sine.current = 0.0f;
            sine.active = 1;
            return;
        }
        sine.current = 1.0f;
        sine.active = 0;
        return;
    }
    fade.End();
    SetModelOpacity(detail[unk2BC], 1.0f, false);
    RemoveOtherDetailModels(layout);
}

} // namespace EC

// From src/World/0x005CCBC0_EC_ChunkTile_SetDetail.cpp
namespace EC
{
// FUNCTION: 0x005CCBC0
void ChunkTile::SetDetail(int d, void *layout, bool block)
{
    if (layout != 0 && *((char *)layout + 0x561) != 0)
    {
        d = 0;
    }
    if (d == unk2BC)
    {
        return;
    }
    if (((int *)&records[d].unkB0)[5] != 0 && d != 1)
    {
        if (!unk288->LoadDetailRim(d, block))
        {
            return;
        }
    }
    unk2B8 = unk2BC;
    unk2BC = d;
    int old = unk2B8;
    void *oldModel = detail[old];
    (void)0;
    if (((int *)&records[d].unkB0)[5] == 0)
    {
        detail[d] = 0;
        if (unk2B8 != -1)
        {
            float one = 1.0f;
            float zero = 0.0f;
            ((FloatRamp *)&sine)->Begin(&zero, &one, fade.Begin());
        }
        else
        {
            RemoveOtherDetailModels(layout);
        }
        return;
    }
    if (old != -1 && oldModel != 0 &&
        ((ECBase::ECString *)&records[d].unkB0)->operator==(*(ECBase::ECString *)&records[old].unkB0))
    {
        unk288->AddDetailRef(unk2BC);
        unk288->ReleaseDetailRef(unk2B8);
        detail[unk2B8] = 0;
        if (block == 1)
        {
            ReplaceModelResource(oldModel, &records[d]);
            PlaceModel((DetailModel *)oldModel, layout, 0);
            return;
        }
        task = new GraphicsStructures::ConstructLightmapForExistingModelTask(
            &waitEvent, &records[d].unkB0, oldModel, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId());
        if (!((Multithreading::ThreadManager *)Multithreading::ThreadManager::Get())->IsShuttingDown())
            ((Multithreading::ThreadManager *)Multithreading::ThreadManager::Get())
                ->QueueTask((Multithreading::Task *)task, 0);
        return;
    }
    else
    {
        unk288->AddDetailRef(unk2BC);
        if (block == 1)
        {
            void *m = ModelPlacement::CreateObject(&records[d]);
            PlaceModel((DetailModel *)m, layout, 0);
            return;
        }
        task = (GraphicsStructures::ConstructLightmapForExistingModelTask *)new GraphicsStructures::ConstructObjectTask(
            &waitEvent, &records[d].unkB0, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId());
    }
    if (((Multithreading::ThreadManager *)Multithreading::ThreadManager::Get())->IsShuttingDown())
    {
        return;
    }
    ((Multithreading::ThreadManager *)Multithreading::ThreadManager::Get())->QueueTask((Multithreading::Task *)task, 0);
}

} // namespace EC

// From src/World/0x005CCE80_EC_ChunkTile_DropToCoarseDetail.cpp
namespace EC
{
// FUNCTION: 0x005CCE80
void ChunkTile::DropToCoarseDetail(void *layout)
{
    if (unk2BC == 0)
    {
        unk288->ReleaseDetailRef(0);
        unk2BC = 1;
        unk2B8 = -1;
        unk288->AddDetailRef(1);
        PlaceModel((DetailModel *)unk284, layout, 0);
    }
}

} // namespace EC

// From src/World/0x005CCFE0_EC_ChunkTile_ChooseDetail.cpp
namespace EC
{
// FUNCTION: 0x005CCFE0
void ChunkTile::ChooseDetail(void *pos, void *layout)
{
    V4 dv;
    __m128 bs = boundsSphere.m;
    dv.m = _mm_sub_ps(*(const __m128 *)pos, bs);
    char *layoutBytes = (char *)layout;
    bool flag;
    float dist = LenSq(dv);
    unsigned int detailIndex = 1;
    distSq = dist;
    flag = true;
    if (!(radiusSq > dist))
    {
        flag = false;
    }
    switch (unk2BC)
    {
    case -1:
        detailIndex = !(dist < unk2A8 * unk2A8);
        flag = true;
        break;
    case 0: {
        if (!(Sq(unk2B0 + unk2A8) < dist))
        {
            detailIndex = 0;
        }
        break;
    }
    case 1: {
        if (dist < Sq(unk2A8 - unk2B0))
        {
            detailIndex = 0;
            if (dist < unk2AC)
            {
                flag = true;
            }
        }
        break;
    }
    }
    if (*(char *)(layoutBytes + 0x580) != 0 && detailIndex == 1)
    {
        float *t = (float *)(layoutBytes + 0x570);
        V4 a;
        a.x = t[0];
        a.y = t[1];
        a.z = t[2];
        V4 d;
        d.m = _mm_sub_ps(bs, a.m);
        if (LenSq(d) < unk2A8 * unk2A8)
        {
            detailIndex = 0;
        }
    }
    if (*(char *)(layoutBytes + 0x581) != 0)
    {
        flag = false;
    }
    SetDetail((int)detailIndex, layout, flag);
}

} // namespace EC

// From src/World/0x005CD180_EC_ChunkTile_Update.cpp
namespace EC
{
// FUNCTION: 0x005CD180
void ChunkTile::Update(float dt, void *pos, void *layout)
{
    if (fade.active)
    {
        ((Math::SineFade *)&sine)->Advance(dt);
        float f = sine.fraction;
        if (f >= 1.0f)
        {
            SetModelOpacity(detail[unk2BC], 1.0f, false);
            RemoveOtherDetailModels(layout);
            fade.End();
            return;
        }
        float t;
        float opacity;
        if (f < 0.5f)
        {
            t = f + f;
            opacity = 1.0f;
        }
        else
        {
            t = 1.0f;
            opacity = (1.0f - f) + (1.0f - f);
        }
        SetModelOpacity(detail[unk2BC], t, true);
        SetModelOpacity(detail[unk2B8], opacity, false);
        return;
    }
    if (task != 0)
    {
        if (waitEvent.Wait(0))
        {
            PlaceModel((DetailModel *)((Job *)task)->child, layout, 0);
            delete task;
            task = 0;
        }
    }
    else
    {
        ChooseDetail(pos, layout);
    }
}

} // namespace EC

// From src/World/0x005CD690_EC_ChunkTile_ChunkTile.cpp
namespace EC
{
// FUNCTION: 0x005CD690
ChunkTile::~ChunkTile()
{
    if (unk2EC != 0)
    {
        waitEvent.Wait(0xffffffff);
        Job *child = unk2EC->child;
        if (child != 0)
        {
            child->Release(1);
        }
        if (unk2EC != 0)
        {
            unk2EC->Release(1);
        }
        unk2EC = 0;
    }
}

} // namespace EC

// From src/World/0x005CD920_EC_ChunkTile_CollectModels.cpp
namespace EC
{
// FUNCTION: 0x005CD920
void ChunkTile::CollectModels(void *outVector)
{
    if (!(distSq / radiusSq > 2500.0))
    {
        ECBase::ECDynArray<unsigned int> *out = (ECBase::ECDynArray<unsigned int> *)outVector;
        unsigned int *p = slots;
        int i = 2;
        do
        {
            if (*p != 0)
            {
                out->push_back(*p);
            }
            p = p + 1;
            i = i - 1;
        } while (i != 0);
    }
}

} // namespace EC

// From src/World/0x005CE950_EC_ChunkTile_ChunkTile.cpp
// FUNCTION: 0x005CE950
EC::ChunkTile::ChunkTile(void *owner)
    : unk288((EC::CExteriorChunk *)owner), unk2A0(1.0f), unk2A4(1.0f), unk2A8(0.0f), unk2AC(0.0f), unk2B0(0.0f),
      unk2B4(0.0f), unk2B8(-1), unk2BC(-1), unk2E8(false), unk2EC(0), waitEvent(0, 0)
{
    unk280 = 0;
    unk284 = 0;
}
