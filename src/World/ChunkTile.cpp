// The original translation unit of the object 0x005CBC90..0x005CF910 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// Keep each header's private support declarations separate.
#include "PCH/WorldPCH.h"
#define NOMINMAX

// Keep this expression at x87 precision until the result is passed to SetLod.
#define SPEEDTREE_LOD_MAX(value, low) ((value) > (low) ? (value) : (low))
#define SPEEDTREE_LOD_MIN(value, high) ((value) < (high) ? (value) : (high))
#include "dao_vc8_intrin.h"
#include "IntLimits.h"
#include <windows.h>
#include <xmmintrin.h>
#include <ctype.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <hash_map>
#include <new>
#include <string>
#include <vector>
#include "ECBase/ECString.h"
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
#include "Graphics/IRenderable.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialObjectInstance.h"
#include "EC/ChunkManager.h"
#include "Multithreading/ThreadManager.h"
#include "ECBase/ECDynArrayOps.h"
#include "Math/Vector3f.h"
#include "ECResMan/ResMan.h"
#include "Graphics/IBaseObject.h"
#include "TreeInstance.h"
#include "GraphicsStructures/SpeedTreeLibrary.h"
#include "GraphicsStructures/SpeedTreeModel.h"
#include "GraphicsStructures/SpeedTreeInstance.h"
#include "GraphicsStructures/SpeedTreeForest.h"
#include "EC/ModelPlacement.h"
#include "Gff4/ListReader.h"
#include "Gff4/TemplateView.h"
#include "Angle.h"
#include "SpeedTree.h"
#include "Graphics/Batch.h"
#include "Renderer/ObjectNodeLightReference.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/VertexElement.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "GraphicsStructures/ObjectNodeLightProbe.h"
#include "Graphics/GraphicsDriver.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Renderer/LightManagerDefault.h"
#include "Renderer/LightSlot.h"
#include "Math/Matrix4x4f.h"
#include "Graphics/MaterialObjectManager.h"
#include "Renderer/VertexStreamList.h"
#include "String/String.h"
#include "GraphicsStructures/BillboardVertex.h"
#include "Math/VectorUA4f.h"
#include "dao_x87.h"
#include "Math/SineFade.h"
#include "IRoomLayout.h"
#include "EC/ModelPlacementArray.h"
#include "TreeInstanceArray.h"
#include "FreeLODMemoryTask.h"
#include "IAreaLayout.h"
#include "Renderer/FrameBufferEffects.h"
#include "ECMemory/Pools.h"
#include "Quaternion.h"
#include "ResRef.h"
#include "Map.h"
#include "WStringMap.h"
#include "WorldDatabase.h"
#include "FixedArray.h"
#include "Core/Vector.h"
#include "CCArea.h"
#include "EC/ModelPlacementOverrides.h"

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

__forceinline float Sq(float x)
{
    return x * x;
}

__forceinline float LenSq(V4 &d)
{
    return (d.y * d.y + d.x * d.x) + d.z * d.z;
}

} // namespace EC

template __declspec(noinline) bool std::vector<EC::ChunkTile *>::empty() const;

template __declspec(noinline) void std::vector<int>::resize(unsigned int);

namespace Multithreading
{
void Yield();

}

extern float g_cutoffFade;

extern unsigned char g_captureMovie;

// CountModelUses shares the model-count map used by CRoom::CountModelUses.
struct RoomModelUse
{
    ECBase::ECString name;
    unsigned int renderableNodes;
    int primitives;
};

struct RoomModelUseCompare : stdext::hash_compare<RoomModelUse>
{
    size_t operator()(const RoomModelUse &key) const
    {
        return const_cast<ECBase::ECString &>(key.name).LowerCaseCrc32();
    }

    bool operator()(const RoomModelUse &left, const RoomModelUse &right) const
    {
        return const_cast<ECBase::ECString &>(left.name).LowerCaseCrc32() <
               const_cast<ECBase::ECString &>(right.name).LowerCaseCrc32();
    }
};

typedef stdext::hash_map<RoomModelUse, int, RoomModelUseCompare> RoomModelCounts;

// From src/Core/0x004CB490_Math_ReciprocalNR.cpp

namespace Math
{
float __cdecl ReciprocalNR(float x);

}

// The exe calls these out of line (empty 0x0086BEE0, folded across pointer
// element types).
template __declspec(noinline) bool std::vector<GraphicsStructures::SpeedTreeInstance *>::empty() const;

extern Eclipse::IGraphicsInternal *g_graphics;

extern ECBase::ECDynArray<GraphicsStructures::SpeedTreeInstance *> g_fadedTreeInstances;

extern Math::Vector4f g_speedTreeCameraPosition;

extern Renderer::ICameraInternal *g_speedTreeCamera;

extern bool g_inUmbraDepthPass;

extern unsigned char g_depthPassColorWrite;

bool g_shadowPartitionActive;

namespace Math
{
int __cdecl IsWithinTolerance(float a, float b, float tol);

}

static __forceinline unsigned int CrcOf(const ECBase::ECString &s)
{
    return Crc32Wide(s.c_str(), (int)s.size());
}

template <> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::basic_string();

// ChunkTile constant in .rdata (0x00AFFE88; 0x00AFFE84 s_fadeSeconds and 0x00AFFE8C PI are already emitted).
// External linkage keeps the non-COMDAT .rdata constant intact as in DAOrigins.exe.
extern const float kChunkTileFadeDistanceSq = 2500.0f; // 0x00AFFE88

namespace EC
{
// FUNCTION: 0x0054E770
ModelPlacementOverrides::ModelPlacementOverrides(Math::VectorUA4f v) : parameters(), value(&v)
{
}
} // namespace EC

// FUNCTION: 0x005CBC20
float EC::TileFade::Begin()
{
    static const float s_fadeSeconds = 0.1f;
    float result = s_fadeSeconds;
    if (!active)
    {
        active = true;
        ++s_activeCount;
        if (s_activeCount > 5)
        {
            result = 0.0001f;
        }
    }
    return result;
}

__declspec(noinline) EC::TileFade::TileFade() : active(0)
{
}

__declspec(noinline) bool EC::CExteriorChunk::EnsurePoolId(int)
{
    return true;
}

// FUNCTION: 0x005CBC60
void EC::TileFade::End()
{
    if (active)
    {
        active = false;
        --s_activeCount;
    }
}

// FUNCTION: 0x005CBC70
void EC::CExteriorChunk::AddDetailRef(int detail)
{
    if (detail != 1)
    {
        detailRefs[detail]++;
    }
}

// From src/Core/0x005CBC90_Math_SineEase.cpp
// FUNCTION: 0x005CBC90
float Math::SineEase::operator()(const float &from, const float &to, float t)
{
    float x = (float)(t * 3.1415927410125732 - 1.5707963705062866);
    float s = (float)sin(x);
    float h = (float)((s + 1.0) * 0.5);
    return (to - from) * h + from;
}

// FUNCTION: 0x005CBCF0
EC::TileFade::~TileFade() throw()
{
    End();
}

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
    double farDist = radius / 0.05240999907255173;
    double farD = (farDist < 160.0) ? 160.0 : farDist;
    unk2B4 = (float)farD;
}

} // namespace EC

// folded in the exe with Stub::GetDword_0x0 (0x004621C0)
TreeInstance *TreeInstanceArray::GetData()
{
    return data;
}

// FUNCTION: 0x005CBDE0
void EC::CExteriorChunk::BuildTreeForests(ChunkManager *mgr)
{
    if ((treeForestFlags & 1) == 0)
    {
        GraphicsStructures::SpeedTreeLibrary *tree = mgr->f534;
        if (tree != 0)
        {
            if (collisionTreeForest == 0)
            {
                collisionTreeForest = new GraphicsStructures::SpeedTreeForest(detailNames[0], false);
            }
            if (plainTreeForest == 0)
            {
                plainTreeForest = new GraphicsStructures::SpeedTreeForest(detailNames[0], true);
            }
            unsigned count = treeInstances.count;
            TreeInstance *records = treeInstances.GetData();
            Math::Vector4f position;
            position.x = 0.0f;
            position.y = 0.0f;
            position.z = 0.0f;
            Quaternion orient(0.0f, 0.0f, 0.0f, 1.0f);
            srand((unsigned)time(0));
            if (count > 0)
            {
                for (unsigned i = 0; i < count; ++i)
                {
                    TreeInstance *rec = &records[i];
                    GraphicsStructures::SpeedTreeModel *modelPtr = tree->GetModel(rec->id);
                    if (modelPtr != 0)
                    {
                        GraphicsStructures::SpeedTreeInstance *inst =
                            static_cast<GraphicsStructures::SpeedTreeInstance *>(modelPtr->CreateInstance());
                        Math::Vector4f rotated;
                        const Quaternion &rotation = reinterpret_cast<const Quaternion &>(rotationX);
                        Vector3 *rv = Quaternion::RotateVector(reinterpret_cast<Vector3 *>(&rotated), &rotation,
                                                               reinterpret_cast<const Vector3 *>(&rec->position));
                        position.v = _mm_add_ps(_mm_load_ps(&positionX), _mm_load_ps(&rv->x));
                        Quaternion product;
                        orient = *Quaternion::Multiply(&product, reinterpret_cast<const Quaternion &>(rec->orientation),
                                                       rotation);
                        inst->SetPosition(&position);
                        inst->SetOrientation(&orient);
                        inst->SetScale(rec->scale);
                        inst->windMatrixOffset = static_cast<float>(rand() % 100);
                        inst->SetTint(&rec->tintRed);
                        inst->SetDrawDistance(static_cast<signed char>(rec->drawDistance));
                        if (roomId != -3)
                        {
                            void *scene = mgr->scene->GetPhysicsScene(0);
                            inst->AttachToPhysicsScene(scene);
                        }
                        int ncol = modelPtr->GetNumCollisionObjects();
                        if (ncol > 0)
                            collisionTreeForest->AddInstance(inst);
                        else
                            plainTreeForest->AddInstance(inst);
                    }
                }
            }
            bool billboard = !g_captureMovie && roomId == -3;
            collisionTreeForest->BuildBillboards(billboard);
            plainTreeForest->BuildBillboards(billboard);
            if (count)
            {
                treeForestFlags |= 1;
                mgr->scene->umbraScene->AddNode(collisionTreeForest);
                mgr->scene->umbraScene->AddNode(plainTreeForest);
            }
        }
    }
}

// FUNCTION: 0x005CC0D0
bool EC::CExteriorChunk::LoadDetailRim(int detail, bool blocking)
{
    ECBase::ECString &name = detailNames[detail];
    ECBase::ECString rim = name + L".rim";
    ECResMan::ResMan *manager = ECResMan::Manager();
    ECBase::ECString gpu = rim;
    ECResMan::GpuRimName(&gpu);
    bool gpuRegistered = manager->IsRimRegistered(&gpu);
    if (!manager->IsRimRegistered(&rim))
    {
        if (gpu.size() && gpuRegistered)
        {
            unsigned int length = detailNames[detail].size();
            if (length < 4 || name.Right(4) != L".gpu")
                name.append(L".gpu");
            rim = name + L".rim";
        }
        else
        {
            return true;
        }
    }

    int state = manager->GetRimLoadState(&rim);
    int gpuState = 2;
    if (gpuRegistered)
        gpuState = manager->GetRimLoadState(&gpu);
    if (detail == 1)
        return true;

    if (blocking == true)
    {
        switch (state)
        {
        case 2:
            if (gpuRegistered)
                while (gpuState == 1 || gpuState == 0)
                    gpuState = manager->GetRimLoadState(&gpu);
            return gpuState == 2;
        case 1:
            do
            {
                state = manager->GetRimLoadState(&rim);
            } while (state == 1);
            if (gpuRegistered)
                while (gpuState == 1 || gpuState == 0)
                    gpuState = manager->GetRimLoadState(&gpu);
            return state == 2 && gpuState == 2;
        case 3:
            do
            {
                state = manager->GetRimLoadState(&rim);
                Multithreading::Yield();
            } while (state == 3);
            if (gpuRegistered)
                while (gpuState == 3)
                {
                    gpuState = manager->GetRimLoadState(&gpu);
                    Multithreading::Yield();
                }
            // Fall through to request the RIM with its assigned pools.
        default:
            if (poolIds[detail] != -1 || EnsurePoolId(detail))
            {
                manager->LoadRim(&rim, false, 0, 0, -1, poolIds[detail], poolIds[detail + 2]);
                return true;
            }
            return false;
        }
    }
    switch (state)
    {
    case 2:
        return gpuState != 1 && gpuState != 0;
    case 0:
        if (poolIds[detail] != -1 || EnsurePoolId(detail))
            manager->LoadRim(&rim, true, 0, 0, -1, poolIds[detail], poolIds[detail + 2]);
        return false;
    // Separate case bodies preserve VC8's jump table.
    case 1:
        return false;
    case 3:
        return false;
    default:
        return false;
    }
}

namespace Math
{
float __cdecl FastSqrtNoRefine(float x);

float __stdcall Lerp(float a, float b, float t);

} // namespace Math

// FUNCTION: 0x005CC4D0
void Math::SineFade::Advance(float dt)
{
    float zero = 0.0f;
    float one = 1.0f;
    if (duration > zero && elapsed < duration)
    {
        elapsed += dt;
        if (duration < elapsed)
        {
            elapsed = duration;
        }
        fraction = elapsed / duration;
        if (fraction >= one)
        {
            fraction = one;
            active = false;
        }
        current = ease(from, to, fraction);
    }
}

// From src/World/0x005CC5D0_EC_ModelPlacement_CreateObject.cpp
// FUNCTION: 0x005CC5D0
void *EC::ModelPlacement::CreateObject(void *placement)
{
    ModelPlacement *self = (ModelPlacement *)placement;
    void *result = 0;
    if (self->objectParams.name.size() != 0)
    {
        GraphicsStructures::GraphicsStructuresManager *m = GraphicsStructures::GraphicsStructuresManager::Get();
        result = m->CreateObject(&self->objectParams);
    }
    return result;
}

namespace EC
{
// FUNCTION: 0x005CC600
void __cdecl ChunkTile::ReplaceModelResource(void *model, void *detailRecord)
{
    ModelPlacement *rec = static_cast<ModelPlacement *>(detailRecord);
    if (rec->objectParams.name.size() != 0)
    {
        GraphicsStructures::GraphicsStructuresManager::Get()->ApplyLightmapToExistingModel(
            model, &rec->objectParams, GetMaxInt(), ECMemory::GetCurrentPoolId());
    }
}

} // namespace EC

// FUNCTION: 0x005CC640
void EC::CExteriorChunk::ReleaseDetailRef(int level)
{
    if (level != 1)
    {
        detailRefs[level]--;
        if (detailRefs[level] <= 0)
        {
            detailRefs[level] = 0;
            ECResMan::Manager()->ReleaseRim(detailNames[level] + L".rim");
            QueueFreeLevelMemory(level);
        }
    }
}

// FUNCTION: 0x005CC6F0
unsigned int ECBase::ECString::LowerCaseCrc32()
{
    return CrcOf(ToLowerAscii());
}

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
        reinterpret_cast<Graphics::IRenderable *>(static_cast<char *>(model) - 4)->GetRenderableNodes();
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

// FUNCTION: 0x005CCEE0
int EC::CExteriorChunk::GetState()
{
    for (unsigned int i = 0; i < chunks.InlineSize(); ++i)
    {
        if (chunks[i]->currentDetail == 0)
        {
            return 7;
        }
    }
    return 6;
}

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

// FUNCTION: 0x005CD2D0
bool EC::CExteriorChunk::IsLoadPending()
{
    ChunkTile **begin;
    ChunkTile **end;
    chunks.GetRange(&begin, &end);
    ChunkTile **it = begin;
    while (it != end)
    {
        if ((*it)->task != 0)
            return true;
        ++it;
    }
    return false;
}

// From src/World/0x005CD610_EC_ModelPlacement_ModelPlacement.cpp
// FUNCTION: 0x005CD610
EC::ModelPlacement::~ModelPlacement()
{
}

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

// FUNCTION: 0x005CD970
void EC::CExteriorChunk::ReadRmlHeader(Gff4::StructReader *reader, ChunkManager *parent)
{
    struct
    {
        int reserved[2];
        int minusOne;
        Gff4::TemplateView view;
    } scratch;
    Math::Vector4f pos;
    Math::Vector4f defA;
    defA.x = 0.0f;
    defA.y = 0.0f;
    defA.z = 0.0f;
    {
        Gff4::TemplateView first;
        reader->ReadFloatVector3(&pos, reader->GetTemplateView(&first)->FindFieldById(4), &defA.x);
    }
    {
        Math::Vector4f tmp;
        *reinterpret_cast<__m128 *>(&positionX) = pos.v;
        tmp.x = 0.0f;
        tmp.y = 0.0f;
        tmp.z = 0.0f;
        tmp.w = 1.0f;
        Math::Vector4f *q = static_cast<Math::Vector4f *>(reader->ReadFloatVector4ById(&pos, 5, &tmp));
        rotationX = q->x;
        rotationY = q->y;
        rotationZ = q->z;
        rotationW = q->w;
        if (parent != 0)
        {
            parent->GetRoomBoundsMin(&pos, roomId);
            parent->GetRoomBoundsMax(&defA, roomId);
            SetBounds(&pos, &defA);
            tmp.v = _mm_add_ps(_mm_load_ps(&pos.x), defA.v);
            Math::Vector4f *d = static_cast<Math::Vector4f *>(Vector3::DivideScalar(&scratch.view, &tmp, 2.0f));
            *reinterpret_cast<__m128 *>(&layoutBoundsCenter) = d->v;
        }
        unsigned char def = 1;
        Gff4::Field *fld0 = reader->GetTemplateView(&scratch.view)->FindFieldById(0xbef);
        unsigned char flag = reader->ReadByte(fld0, &def);
        dynShadowEnabled = (signed char)flag > 0;
        void *f = reader->GetTemplateView(&scratch.view)->FindFieldById(0xc23);
        if (f != 0)
        {
            const Math::Vector4f *unitZW = Math::Vector4f::UnitZW();
            defA.x = -unitZW->x;
            defA.y = -unitZW->y;
            defA.z = -unitZW->z;
            defA.w = unitZW->w;
            reader->ReadFloatVector4(&tmp, reader->GetTemplateView(&scratch.view)->FindFieldById(0xc23), &defA.x);
            dynShadowDirection = tmp;
        }
        else
        {
            reader->GetTemplateView(&scratch.view)->FindFieldById(0xbee);
            const Vector3 *unitZ = (Vector3 *)&Vector3f::UnitZ();
            defA.x = -unitZ->x;
            defA.y = -unitZ->y;
            defA.z = -unitZ->z;
            reader->ReadFloatVector3(&pos, reader->GetTemplateView(&scratch.view)->FindFieldById(0xbee), &defA.x);
            tmp.x = pos.x;
            tmp.y = pos.y;
            tmp.z = pos.z;
            tmp.w = 0.0f;
            dynShadowDirection = tmp;
        }
        ReadTreeInstances(reader);
        lightVisList.resize(0);
        scratch.minusOne = -1;
        lightVisList.push_back(scratch.minusOne);
    }
}

// From src/World/0x005CE1B0_EC_ModelPlacementArray_ModelPlacementArray.cpp
// FUNCTION: 0x005CE1B0
EC::ModelPlacementArray::~ModelPlacementArray()
{
    if (base != 0)
    {
        delete[] base;
    }
}

// FUNCTION: 0x005CE1E0
EC::CExteriorChunk::~CExteriorChunk()
{
    for (unsigned int i = 0; i < chunks.InlineSize(); ++i)
    {
        delete *chunks.GetOrDefault(i);
    }
    chunks.Clear(false);
    QueueFreeLevelMemory(0);
}

// FUNCTION: 0x005CE2F0
inline float IRoomLayout::GetFogMaxDistance()
{
    return fogMaxDistance;
}

// FUNCTION: 0x005CE300
inline float IRoomLayout::GetFogMinDistance()
{
    return fogMinDistance;
}

// FUNCTION: 0x005CE310
inline float IRoomLayout::GetFogMaxIntensity()
{
    return fogMaxIntensity;
}

// FUNCTION: 0x005CE320
inline void IRoomLayout::SetFogMaxDistance(float value)
{
    fogMaxDistance = value;
}

// FUNCTION: 0x005CE330
inline void IRoomLayout::SetFogMinDistance(float value)
{
    fogMinDistance = value;
}

// FUNCTION: 0x005CE340
inline void IRoomLayout::SetFogMaxIntensity(float value)
{
    fogMaxIntensity = value;
}

// FUNCTION: 0x005CE350
inline GraphicsStructures::SpeedTreeForest *IRoomLayout::GetCollisionTreeForest()
{
    return (GraphicsStructures::SpeedTreeForest *)(collisionTreeForest);
}

// FUNCTION: 0x005CE360
inline GraphicsStructures::SpeedTreeForest *IRoomLayout::GetPlainTreeForest()
{
    return (GraphicsStructures::SpeedTreeForest *)(plainTreeForest);
}

// FUNCTION: 0x005CE370
inline int EC::CExteriorChunk::GetIndex()
{
    return cellIndex;
}

// FUNCTION: 0x005CE380
inline bool EC::CExteriorChunk::IsLoaded()
{
    return loadState == 1 ? true : false;
}

// FUNCTION: 0x005CE390
inline int *EC::CExteriorChunk::GetModelPlacements()
{
    return reinterpret_cast<int *>(&placements);
}

// FUNCTION: 0x005CE3A0
inline void IRoomLayout::SetFogColor(const Math::Vector4f &value)
{
    fogColor.v = value.v;
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void IRoomLayout::Update(float, void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void IRoomLayout::CountModelUses(void *)
{
}

// FUNCTION: 0x005CE3C0
inline int EC::CExteriorChunk::GetModelPlacementCount()
{
    return placements.count;
}

// From src/World/0x005CE3D0_EC_CExteriorChunk_GetSceneObject.cpp
// FUNCTION: 0x005CE3D0
inline void *EC::CExteriorChunk::GetSceneObject(unsigned int index)
{
    return sceneObjects[index];
}

// FUNCTION: 0x005CE410
inline void EC::CExteriorChunk::Update(float dt, void *layout)
{
    if (collisionTreeForest != 0 && g_cutoffFade != cutoffFade)
    {
        cutoffFade = g_cutoffFade;
        collisionTreeForest->stamp = -1;
    }
    ECBase::ECDynArray<GraphicsStructures::Object *> *objects = &sceneObjects;
    objects->Clear(false);
    Math::Vector4f position;
    position.v = static_cast<ChunkManager *>(layout)->streamPoint.v;
    ChunkTile **begin;
    ChunkTile **end;
    chunks.GetRange(&begin, &end);
    ChunkTile **tile = begin;
    if (tile < end)
    {
        do
        {
            (*tile)->Update(dt, &position, layout);
            (*tile)->CollectModels(objects);
            ++tile;
        } while (tile < end);
    }
}

// FUNCTION: 0x005CE4C0
inline void EC::CExteriorChunk::Unload(void *layout, int flag)
{
    ChunkManager *area = static_cast<ChunkManager *>(layout);
    if (static_cast<unsigned char>(flag))
    {
        for (unsigned i = 0; i < chunks.size(); ++i)
        {
            chunks[i]->DropToCoarseDetail(area);
        }
        goto done;
    }
    {
        for (unsigned i = 0; i < chunks.size(); ++i)
        {
            chunks[i]->currentDetail = -1;
            chunks[i]->RemoveOtherDetailModels(area);
            delete chunks[i];
        }
    }
    chunks.Clear(false);
    loadState = 2;
    if (roomId == -3)
    {
        for (unsigned i = 0; i < sceneObjects.size(); ++i)
        {
            area->scene->RemoveObject(sceneObjects[i], false);
            delete sceneObjects[i];
        }
        sceneObjects.Clear(false);
        if (roomId != -3)
            goto rim;
    }
    else
    {
    rim:
        for (int k = 0; k < 2; k++)
        {
            ECResMan::Manager()->ReleaseRim(detailNames[k] + L".rim");
        }
    }
    if (collisionTreeForest != 0)
    {
        Renderer::EclipseUmbraScene *sc = area->scene->umbraScene;
        sc->RemoveNode(collisionTreeForest);
        area->scene->umbraScene->RemoveNode(plainTreeForest);
        collisionTreeForest->DeleteAllInstances();
        if (collisionTreeForest != 0)
        {
            delete collisionTreeForest;
        }
        collisionTreeForest = 0;
    }
    if (plainTreeForest != 0)
    {
        plainTreeForest->DeleteAllInstances();
        if (plainTreeForest != 0)
        {
            delete plainTreeForest;
        }
        plainTreeForest = 0;
    }
done:
    sceneObjects.Clear(false);
}

// From src/World/0x005CE8A0_EC_ModelPlacement_ModelPlacement.cpp
// FUNCTION: 0x005CE8A0
EC::ModelPlacement::ModelPlacement() : overrides(Math::VectorUA4f())
{
    cutAwayOverride = 0;
    isProp = 0;
}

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

static __forceinline int ReadScatterOffset(unsigned int offset, char *data)
{
    int value;
    memcpy(&value, data + offset, sizeof(value));
    return value;
}

// LoadTileLevel uses the same based-pointer read for the model list offset.
static __forceinline int ReadModelOffset(unsigned int offset, char *data)
{
    void *base = reinterpret_cast<void *>(offset);
    int __based(base) *value = (int __based(base) *)(unsigned int)data;
    return *value;
}

static __forceinline void ReadList(Gff4::ListReader &list, Gff4::StructReader &root, unsigned int id,
                                   int (*readOffset)(unsigned int, char *))
{
    Gff4::Field *field = root.GetTemplateView().FindFieldById(id);
    int offset;
    if (field == 0 || (offset = readOffset(field->offset, root.dataPtr)) == -1)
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
        list.listAddress = image + root.image->dataOffset + offset;
        list.imageAddress = image;
        list.imageSize = root.imageSize;
        list.elementType = type;
    }
}

// FUNCTION: 0x005CEA80
void EC::CExteriorChunk::LoadRml(ChunkManager *parent)
{
    Resources res = Resources::Find(name + L".rml", DAT_00AF046C);
    if (res.resource == 0)
    {
        return;
    }

    int size = res.Size();
    Gff4::ImageView img(res.Data(), size);
    Gff4::StructReader root;
    img.GetRootStructReader(&root);
    ReadRmlHeader(&root, parent);

    Gff4::ListReader scatter;
    ReadList(scatter, root, 0xd25, ReadScatterOffset);
    Gff4::ListReader models;
    ReadList(models, root, 0xbea, ReadModelOffset);
    unsigned int scatterCount = 0;
    if (scatter.first)
    {
        scatterCount = *scatter.first;
    }
    unsigned int modelCount = models.first ? *models.first : 0;
    unsigned int total = scatterCount + modelCount;

    unsigned i = 0;
    if (i >= total)
        return;
    unsigned scatterIndex = i - modelCount;
    do
    {
        {
            EC::ModelPlacement placement;
            if (i < modelCount)
            {
                Gff4::StructReader item = models.GetStructElement(i);
                ReadModelPlacement(&item, &placement);
            }
            else
            {
                Gff4::StructReader item = scatter.GetStructElement(scatterIndex);
                ReadScatterObject(&item, &placement);
            }

            void *created = EC::ModelPlacement::CreateObject(&placement);
            GraphicsStructures::Object *sceneObject = static_cast<GraphicsStructures::Object *>(created);
            if (created != 0)
            {
                Graphics::ISceneInstance *scene = parent->scene;
                scene->PlaceModelObject(static_cast<Graphics::IBaseObject *>(created), this, &placement);
                sceneObjects.push_back(sceneObject);
            }
        }
        // VC8 folds these two paths into a single pair of increments. Merging them in the source changes register
        // allocation.
        if (i < modelCount)
        {
            ++i;
            ++scatterIndex;
        }
        else
        {
            ++i;
            ++scatterIndex;
        }
    } while (i < total);
}

namespace EC
{
// FUNCTION: 0x005CED70
ModelPlacementOverrides::ModelPlacementOverrides(const ModelPlacementOverrides &other) : parameters(other.parameters)
{
}

} // namespace EC

// From src/World/0x005CEDD0_EC_ModelPlacement_operator.cpp
// FUNCTION: 0x005CEDD0
EC::ModelPlacement &EC::ModelPlacement::operator=(const EC::ModelPlacement &other)
{
    const EC::ModelPlacement *o = &other;
    *(__m128 *)this = *(const __m128 *)&other;
    transform.orientationX = o->transform.orientationX;
    transform.orientationY = o->transform.orientationY;
    transform.orientationZ = o->transform.orientationZ;
    transform.orientationW = o->transform.orientationW;
    transform.scale = o->transform.scale;
    defaultAnimation = o->defaultAnimation;
    blendTreeName = o->blendTreeName;
    overrides.parameters = o->overrides.parameters;
    objectParams.operator=(o->objectParams);
    cutAwayOverride = o->cutAwayOverride;
    isProp = o->isProp;
    return *this;
}

// From
// src/World/0x005CEE60_EC_ModelPlacement_ModelPlacement_constEC_ModelPlacement.cpp
// FUNCTION: 0x005CEE60
EC::ModelPlacement::ModelPlacement(const ModelPlacement &src)
    : transform(src.transform), defaultAnimation(src.defaultAnimation), blendTreeName(src.blendTreeName),
      overrides(src.overrides), objectParams(src.objectParams)
{
    cutAwayOverride = src.cutAwayOverride;
    isProp = src.isProp;
}

// From src/World/0x005CEF40_EC_ModelPlacementArray_SetCapacity.cpp
// FUNCTION: 0x005CEF40
void EC::ModelPlacementArray::SetCapacity(unsigned int newCount)
{
    EC::ModelPlacement *old = base;
    unk8 = newCount;
    base = new EC::ModelPlacement[newCount];
    for (unsigned int i = 0; i < count; ++i)
    {
        base[i].operator=(old[i]);
    }
    if (old != 0)
    {
        delete[] old;
    }
}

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
        list.listAddress = image + root.image->dataOffset + offset;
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

// Convert the name before VC8 evaluates the LoadTileLevel arguments.
static __forceinline bool LoadLevelWithRef(EC::CExteriorChunk *chunk, int level, const ECBase::ECString &name,
                                           EC::ChunkManager *&layout)
{
    return chunk->LoadTileLevel(level, name, layout);
}

// FUNCTION: 0x005CF4D0
bool EC::CExteriorChunk::LoadTiles(ChunkManager *layout)
{
    if (chunks.empty())
    {
        int level = 0;
        ECBase::ECString *name = &detailNames[0];
        do
        {
            if (!LoadLevelWithRef(this, level, *name + L".rml", layout))
                return false;
            ++level;
            ++name;
        } while (level < 2);
    }
    rmlLoaded = true;
    return true;
}

// FUNCTION: 0x005CF5A0
void EC::CExteriorChunk::CountModelUses(void *counts)
{
    for (unsigned int i = 0; i < chunks.size(); ++i)
    {
        ChunkTile *tile = *chunks.GetOrDefault(i);
        if (tile != 0)
        {
            ModelPlacement placement(tile->records[0]);
            if (placement.objectParams.name.empty())
            {
                placement.operator=(tile->records[1]);
                if (placement.objectParams.name.empty())
                {
                    Graphics::IBaseObject *object = static_cast<Graphics::IBaseObject *>(
                        GraphicsStructures::GraphicsStructuresManager::Get()->CreateObject(&placement.objectParams));
                    if (object != 0)
                    {
                        {
                            RoomModelUse key;
                            key.name = placement.objectParams.name;
                            static_cast<volatile unsigned int &>(key.renderableNodes) =
                                object->GetRenderableNodeCount();
                            static_cast<volatile int &>(key.primitives) = object->SumNodeBatchPrimitiveCounts();
                            RoomModelCounts &modelCounts = *static_cast<RoomModelCounts *>(counts);
                            int &previousCount = modelCounts[key];
                            int &count = modelCounts[key];
                            count = previousCount + 1;
                        }
                        delete object;
                    }
                }
            }
        }
    }
}

// From src/World/0x005CF760_EC_ModelPlacementArray_ModelPlacementArray.cpp
// FUNCTION: 0x005CF760
EC::ModelPlacementArray::ModelPlacementArray(int count)
{
    unk4 = 0;
    unk8 = 0;
    base = 0;
    if (count != 0)
    {
        SetCapacity(count);
    }
}

// FUNCTION: 0x005CF790
EC::CExteriorChunk::CExteriorChunk(int id, int cellIndex, const ECBase::ECString &name)
    : name(name), placements(0), chunks(0)
{
    cutoffFade = 1.0f;
    unk35C = 0;
    roomId = id;
    this->cellIndex = cellIndex;
    requestedState = 6;
    seenState = 1;
    loadState = 2;
    for (int i = 0; i < 2; ++i)
    {
        if (roomId == -3)
        {
            detailNames[i] = name;
        }
        else
        {
            if (i == 0)
            {
                detailNames[0] = name + L"_0";
            }
            else
            {
                detailNames[i] = name + L"_1";
            }
        }
        detailRefs[i] = 0;
    }
}

void EC::CExteriorChunk::Load(int, void *, bool)
{
}

void EC::CExteriorChunk::SetState(int, ChunkManager *, int)
{
}

bool EC::CExteriorChunk::CanSeeRoom(int)
{
    return true;
}

void EC::CExteriorChunk::SetSeen(int, int)
{
}

// Folded with Stub::ReturnTrue_8 at 0x00821560.
// FUNCTION: 0x00821560
bool EC::CExteriorChunk::LoadRml(const CResRef &, void *)
{
    return true;
}
