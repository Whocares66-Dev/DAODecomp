// Keep each header's private support declarations separate.
#define NOMINMAX
#include "IntLimits.h"
#include <windows.h>
#include <xmmintrin.h>
#include <new>
#include "ECBase/ECString.h"
#include <vector>
#include "Graphics/MaterialStateOverride.h"
#include "EC/ChunkTile.h"
#include "EC/CExteriorChunk.h"
#include "CResRef.h"
#include "Resources.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Math/Vector4f.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialObjectInstance.h"
#include "EC/ChunkManager.h"
#include "Multithreading/ThreadManager.h"
#undef far

namespace ECMemory
{
unsigned int __cdecl GetCurrentPoolId();
}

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
    boundsRadius = radius;
    radiusSq = radius * radius;
    double mid = radius / 0.7770000100135803;
    if (mid < 80.0)
    {
        mid = 80.0;
    }
    detailSwitchDistance = (float)mid;
    float t = (float)(radius / 0.5770000219345093);
    float v = (t > 15.0) ? 15.0f : t;
    blockingDetailDistanceSq = v * v;
    double w = radius * 0.10000000149011612;
    if (10.0 < w)
    {
        w = 10.0;
    }
    detailSwitchHysteresis = (float)w;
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
    ModelPlacement *rec = static_cast<ModelPlacement *>(detailRecord);
    if (rec->objectParams.name.size() != 0)
    {
        GraphicsStructures::GraphicsStructuresManager *mgr = GraphicsStructures::GraphicsStructuresManager::Get();
        // slot 14 (ApplyLightmapToExistingModel): the original loads the slot's address first
        void **slot = &(*(void ***)mgr)[14];
        ((void(__thiscall *)(void *, void *, void *, int, unsigned int))(*slot))(
            mgr, model, &rec->objectParams, GetMaxInt(), ECMemory::GetCurrentPoolId());
    }
}

} // namespace EC

// From src/World/0x005CC770_EC_ChunkTile_RemoveOtherDetailModels.cpp
namespace EC
{
// FUNCTION: 0x005CC770
void ChunkTile::RemoveOtherDetailModels(void *layout)
{
    ChunkManager *lay = static_cast<ChunkManager *>(layout);
    int level = 0;
    DetailModel **slot = detail;
    for (; level < 2; ++level)
    {
        if (level != currentDetail && *slot != 0)
        {
            Graphics::ISceneInstance *scene = lay->scene;
            scene->RemoveObject(*slot, 0);
            if (*slot != 0)
            {
                (*slot)->vslot0(1);
            }
            *slot = 0;
            ownerChunk->ReleaseDetailRef(level);
        }
        ++slot;
    }
}

} // namespace EC

// From src/World/0x005CC7D0_EC_ChunkTile_SetModelOpacity.cpp
template __declspec(noinline) std::vector<Graphics::IRenderableNode *>::size_type std::vector<
    Graphics::IRenderableNode *>::size() const;

static __forceinline Graphics::IRenderableNode **NodeAt(ECBase::ECDynArray<Graphics::IRenderableNode *> *nodes,
                                                        unsigned i)
{
    if (i < nodes->InlineSize())
        return &nodes->CheckedAt(i);
    return &ECBase::ECDynArray<Graphics::IRenderableNode *>::s_default;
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
    ECBase::ECDynArray<Graphics::IRenderableNode *> *nodes =
        ((ECBase::ECDynArray<Graphics::IRenderableNode *> * (__thiscall *)(void *))(*(void ***)((char *)model - 4))[1])(
            (char *)model - 4);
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
                Graphics::MaterialObjectInstance *mi = (Graphics::MaterialObjectInstance *)node->GetMaterialInstance();
                if (mi != 0 && node->GetKind() == 1)
                {
                    mi = (Graphics::MaterialObjectInstance *)node->GetMaterialInstance();
                    Graphics::MaterialStateOverride *mso = &mi->stateOverride;
                    if (!mso->SetMaterialOpacity(5, opacity))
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
                        mso->SetMaterialOpacity(5, opacity);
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
                Graphics::MaterialObjectInstance *mi = (Graphics::MaterialObjectInstance *)node->GetMaterialInstance();
                if (mi != 0 && node->GetKind() == 1)
                {
                    mi = (Graphics::MaterialObjectInstance *)node->GetMaterialInstance();
                    Graphics::MaterialStateOverride *mso = &mi->stateOverride;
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
    if (detail[currentDetail] != 0 && detail[currentDetail] != model)
    {
        ReleaseModel(detail[currentDetail]);
        detail[currentDetail] = 0;
    }
    detail[currentDetail] = model;
    if (model != 0)
    {
        detail[currentDetail] = model;
        model->SetRoom(ownerChunk);
        Graphics::ISceneInstance *scene = static_cast<ChunkManager *>(layout)->scene;
        if (!model->IsInScene(scene))
        {
            scene->PlaceModelObject((Graphics::IBaseObject *)model, ownerChunk, (char *)this + currentDetail * 0x140);
        }
        SetModelOpacity(model, 0.0f, false);
        if (model->GetFlags() & 0x400)
        {
            float d = static_cast<ChunkManager *>(layout)->fb0;
            float b = (float)(d + 70.0);
            double a = d * 1.100000023841858;
            detailSwitchDistance = (float)(a < b ? b : a);
            volatile float rounded = d;
            float r = *(float *)&rounded;
            blockingDetailDistanceSq = r * r;
        }
    }
    else
    {
        ownerChunk->ReleaseDetailRef(currentDetail);
    }
    if (flag == 1 && previousDetail != -1)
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
    SetModelOpacity(detail[currentDetail], 1.0f, false);
    RemoveOtherDetailModels(layout);
}

} // namespace EC

// From src/World/0x005CCBC0_EC_ChunkTile_SetDetail.cpp
namespace EC
{
// FUNCTION: 0x005CCBC0
void ChunkTile::SetDetail(int d, void *layout, bool block)
{
    if (layout != 0 && static_cast<ChunkManager *>(layout)->f561 != 0)
    {
        d = 0;
    }
    if (d == currentDetail)
    {
        return;
    }
    if (((int *)&records[d].objectParams)[5] != 0 && d != 1)
    {
        if (!ownerChunk->LoadDetailRim(d, block))
        {
            return;
        }
    }
    previousDetail = currentDetail;
    currentDetail = d;
    int old = previousDetail;
    void *oldModel = detail[old];
    (void)0;
    if (((int *)&records[d].objectParams)[5] == 0)
    {
        detail[d] = 0;
        if (previousDetail != -1)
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
        ((ECBase::ECString *)&records[d].objectParams)->operator==(*(ECBase::ECString *)&records[old].objectParams))
    {
        ownerChunk->AddDetailRef(currentDetail);
        ownerChunk->ReleaseDetailRef(previousDetail);
        detail[previousDetail] = 0;
        if (block == 1)
        {
            ReplaceModelResource(oldModel, &records[d]);
            PlaceModel((DetailModel *)oldModel, layout, 0);
            return;
        }
        task = new GraphicsStructures::ConstructLightmapForExistingModelTask(
            &waitEvent, &records[d].objectParams, oldModel, GetMaxInt(), ECMemory::GetCurrentPoolId());
        if (!((Multithreading::ThreadManager *)Multithreading::ThreadManager::Get())->IsShuttingDown())
            ((Multithreading::ThreadManager *)Multithreading::ThreadManager::Get())
                ->QueueTask((Multithreading::Task *)task, 0);
        return;
    }
    else
    {
        ownerChunk->AddDetailRef(currentDetail);
        if (block == 1)
        {
            void *m = ModelPlacement::CreateObject(&records[d]);
            PlaceModel((DetailModel *)m, layout, 0);
            return;
        }
        task = (GraphicsStructures::ConstructLightmapForExistingModelTask *)new GraphicsStructures::ConstructObjectTask(
            &waitEvent, &records[d].objectParams, GetMaxInt(), ECMemory::GetCurrentPoolId());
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
    if (currentDetail == 0)
    {
        ownerChunk->ReleaseDetailRef(0);
        currentDetail = 1;
        previousDetail = -1;
        ownerChunk->AddDetailRef(1);
        PlaceModel(coarseDetailModel, layout, 0);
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
    ChunkManager *mgrLayout = static_cast<ChunkManager *>(layout);
    bool flag;
    float dist = LenSq(dv);
    unsigned int detailIndex = 1;
    distSq = dist;
    flag = true;
    if (!(radiusSq > dist))
    {
        flag = false;
    }
    switch (currentDetail)
    {
    case -1:
        detailIndex = !(dist < detailSwitchDistance * detailSwitchDistance);
        flag = true;
        break;
    case 0: {
        if (!(Sq(detailSwitchHysteresis + detailSwitchDistance) < dist))
        {
            detailIndex = 0;
        }
        break;
    }
    case 1: {
        if (dist < Sq(detailSwitchDistance - detailSwitchHysteresis))
        {
            detailIndex = 0;
            if (dist < blockingDetailDistanceSq)
            {
                flag = true;
            }
        }
        break;
    }
    }
    if (mgrLayout->f580 != 0 && detailIndex == 1)
    {
        const Math::Vector4f &t = mgrLayout->lodPosition;
        V4 a;
        a.x = t.x;
        a.y = t.y;
        a.z = t.z;
        V4 d;
        d.m = _mm_sub_ps(bs, a.m);
        if (LenSq(d) < detailSwitchDistance * detailSwitchDistance)
        {
            detailIndex = 0;
        }
    }
    if (mgrLayout->f581 != 0)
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
            SetModelOpacity(detail[currentDetail], 1.0f, false);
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
        SetModelOpacity(detail[currentDetail], t, true);
        SetModelOpacity(detail[previousDetail], opacity, false);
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
    if (pendingModelJob != 0)
    {
        waitEvent.Wait(0xffffffff);
        Job *child = pendingModelJob->child;
        if (child != 0)
        {
            child->Release(1);
        }
        if (pendingModelJob != 0)
        {
            pendingModelJob->Release(1);
        }
        pendingModelJob = 0;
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
    : ownerChunk((EC::CExteriorChunk *)owner), boundsRadius(1.0f), radiusSq(1.0f), detailSwitchDistance(0.0f),
      blockingDetailDistanceSq(0.0f), detailSwitchHysteresis(0.0f), unk2B4(0.0f), previousDetail(-1), currentDetail(-1),
      unk2E8(false), pendingModelJob(0), waitEvent(0, 0)
{
    fineDetailModel = 0;
    coarseDetailModel = 0;
}

extern const unsigned int DAT_00AF046C;
template __declspec(noinline) bool std::vector<EC::ChunkTile *>::empty() const;

static __forceinline int ReadListOffset(unsigned int offset, char *data)
{
    void *base = reinterpret_cast<void *>(offset);
    int __based(base) *value = (int __based(base) *)(unsigned int)data;
    return *value;
}

static __forceinline void ReadTileList(Gff4::ListReader &list, Gff4::StructReader &root, unsigned int id)
{
    Gff4::Field *field = root.GetTemplateView().FindFieldById(id);
    int offset;
    if (field == 0 || (offset = ReadListOffset(field->offset, root.dataPtr)) == -1)
    {
        list.listAddress = 0;
        list.imageAddress = 0;
        list.imageSize = 0;
        list.elementType = ~0u;
    }
    else
    {
        unsigned int type = field->typeWord & 0xffff;
        unsigned int image = reinterpret_cast<unsigned int>(root.image);
        list.listAddress = image + root.image->dataBase + offset;
        list.imageAddress = image;
        list.imageSize = root.imageSize;
        list.elementType = type;
    }
}

static __forceinline float ReadFloatField(Gff4::StructReader &reader, unsigned int id, const float &fallback)
{
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(id);
    return reader.ReadFloat(field, const_cast<float *>(&fallback));
}

// FUNCTION: 0x005CF030
bool EC::CExteriorChunk::LoadTileLevel(int level, const CResRef &resource, ChunkManager *layout)
{
    bool hasTiles = !chunks.empty();
    if (!resource.IsNotEmpty())
        return false;
    ResRef *name = const_cast<CResRef &>(resource);
    Resources res = Resources::Find(ECBase::ECString(name->ToCString()), DAT_00AF046C);
    if (!res.resource)
        return false;
    int size = res.Size();
    Gff4::ImageView image(res.Data(), size);
    Gff4::StructReader root;
    image.GetRootStructReader(&root);
    if (!hasTiles)
        ReadRmlHeader(&root, layout);

    Gff4::ListReader scatter;
    ReadTileList(scatter, root, 0xd25);
    Gff4::ListReader models;
    ReadTileList(models, root, 0xbea);
    unsigned int scatterCount = 0;
    if (scatter.first)
        scatterCount = *scatter.first;
    unsigned int modelCount;
    if (models.first)
        modelCount = *models.first;
    else
        modelCount = 0;
    unsigned int total = scatterCount + modelCount;
    for (unsigned int i = 0; i < total; ++i)
    {
        ChunkTile *tile;
        if (hasTiles)
        {
            tile = chunks[i];
        }
        else
        {
            tile = new ChunkTile(this);
            chunks.push_back(tile);
        }
        ModelPlacement placement;
        Math::Vector4f center(0.0f, 0.0f, 0.0f);
        bounds.GetCenter(&center);
        float radius = 0.0f;
        if (i < modelCount)
        {
            Gff4::StructReader item = models.GetStructElement(i);
            ReadModelPlacement(&item, &placement);
            Math::Vector4f position;
            item.ReadFloatVector3(&position, item.GetTemplateView().FindFieldById(0xcf9), &center.x);
            center.v = position.v;
            radius = ReadFloatField(item, 0xcfa, 0.0f);
        }
        else
        {
            Gff4::StructReader item = scatter.GetStructElement(i - modelCount);
            ReadScatterObject(&item, &placement);
        }
        if (radius == 0.0f && placement.objectParams.name.GetLength() != 0)
            radius = 40.0f;
        tile->records[level].operator=(placement);
        tile->SetBounds(&center, radius);
    }
    sceneObjects.ReserveIfAboveSize(total * 2);
    return true;
}

int EC::TileFade::s_activeCount;

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
#include "ECBase/ECDynArrayOps.h"
