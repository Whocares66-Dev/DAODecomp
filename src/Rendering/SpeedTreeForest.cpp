#include "dao_vc8_intrin.h"
#include <xmmintrin.h>
#include <math.h>
#include "SpeedTree.h"
#include "Graphics/Batch.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Renderer/ObjectNodeLightReference.h"
#include "GraphicsStructures/SpeedTreeModel.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/SpeedTreeForest.h"
#include "GraphicsStructures/SpeedTreeInstance.h"
#include "GraphicsStructures/VertexElement.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "GraphicsStructures/ObjectNodeLightProbe.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/GraphicsDriver.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Renderer/LightManagerDefault.h"
#include "Renderer/LightSlot.h"
#include "Math/Matrix4x4f.h"
#include "GraphicsStructures/SpeedTreeLibrary.h"
#include "Graphics/MaterialObjectManager.h"
#include "Renderer/VertexStreamList.h"
#include "String/String.h"
#include "GraphicsStructures/BillboardVertex.h"
#include "Math/VectorUA4f.h"

// The forest destructor inlines the array destructor and calls vector::_Tidy.
template <> __declspec(nothrow) void std::vector<GraphicsStructures::SpeedTreeForest::ModelGroup *>::_Tidy();
template <> __forceinline ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup *>::~ECDynArray()
{
}

// The exe calls these out of line (empty 0x0086BEE0, folded across pointer
// element types).
template <> bool std::vector<GraphicsStructures::SpeedTreeInstance *>::empty() const;

extern Eclipse::IGraphicsInternal *g_graphics;
extern float g_cutoffFade;

// Keep this expression at x87 precision until the result is passed to SetLod.
#define SPEEDTREE_LOD_MAX(value, low) ((value) > (low) ? (value) : (low))
#define SPEEDTREE_LOD_MIN(value, high) ((value) < (high) ? (value) : (high))
extern ECBase::ECDynArray<GraphicsStructures::SpeedTreeInstance *> g_fadedTreeInstances;

namespace
{

__forceinline int GetLightKind(GraphicsStructures::ILight *light)
{
    typedef int(__thiscall * LightKind)(GraphicsStructures::ILight *);
    return (*reinterpret_cast<LightKind **>(light))[4](light);
}

template <class T> __forceinline T *GetData(ECBase::ECDynArray<T> &a)
{
    return a.size() ? &*a.begin() : 0;
}
} // namespace

// Out-of-line bodies of SpeedTreeInstance's accessors: Cull's register use
// relies on them being in this unit.
__declspec(noinline) bool GraphicsStructures::SpeedTreeInstance::IsActive()
{
    return unk8;
}
__declspec(noinline) void GraphicsStructures::SpeedTreeInstance::SetVisible(bool visible)
{
    if (visible)
    {
        flags |= 2;
        return;
    }
    flags &= ~2u;
}

template <>
void std::vector<GraphicsStructures::SpeedTreeInstance *>::push_back(GraphicsStructures::SpeedTreeInstance *const &);
Math::Vector4f g_speedTreeCameraPosition;
extern Renderer::ICameraInternal *g_speedTreeCamera;
unsigned char g_captureMovie;
extern unsigned char g_inUmbraDepthPass;
extern unsigned char g_depthPassColorWrite;
extern unsigned char g_shadowPartitionActive;

__declspec(noinline) void GraphicsStructures::SpeedTreeInstance::WriteBillboardLod(void *vertices)
{
    float *v = static_cast<float *>(vertices);
    v[0x1C / 4] = billboardFade;
    v[0x6C / 4] = billboardFade;
    v[0xBC / 4] = billboardFade;
    v[0x10C / 4] = billboardFade;
}

namespace GraphicsStructures
{

// FUNCTION: 0x0052CFD0
unsigned char SpeedTreeForest::GetWorldBoundingSphere(Math::Sphere *sphere)
{
    sphere->operator=(this->bounds);
    return true;
}

// FUNCTION: 0x0052E520
void SpeedTreeForest::UpdateCameraMoved()
{
    unsigned int flags = this->drawFlags;
    if ((flags & 0x10000) != 0)
    {
        this->drawFlags = flags | 1;
        return;
    }
    __m128 d = _mm_sub_ps(g_speedTreeCameraPosition.v, this->cameraPos.v);
    this->drawFlags = flags & 0xfffffffe;
    float dist = (d.m128_f32[0] * d.m128_f32[0] + d.m128_f32[1] * d.m128_f32[1]) + d.m128_f32[2] * d.m128_f32[2];
    if (dist > 0.001f)
    {
        this->drawFlags |= 1;
    }
    this->cameraPos.v = g_speedTreeCameraPosition.v;
}

// FUNCTION: 0x00531F10
void *SpeedTreeForest::GetMaterialInstance()
{
    if (this->modelGroups.size() != 0)
    {
        SpeedTreeForest::ModelGroup *g = this->modelGroups[0];
        if (g->instances.size() != 0)
        {
            GraphicsStructures::SpeedTreeInstance *inst = g->instances[0];
            return inst->model->branchMaterial;
        }
    }
    return 0;
}

// FUNCTION: 0x00531FA0
void SpeedTreeForest::UpdateLightProbe()
{
    Renderer::LightManagerDefault *__restrict mgr =
        (Renderer::LightManagerDefault *)g_graphics->GetCurrentScene()->GetManager(1);
    if (mgr != 0 && stamp350 != (unsigned int)mgr->lightsStamp)
    {
        mgr->ChooseForPoint((float *)&bounds.center, bounds.radius, &lightState, 8);
        Renderer::LightGroup *group = &lightState.probeGroup;
        int begin = (int)group->slots.RawFirst();
        int count = begin == 0 ? 0 : ((int)group->slots.RawLast() - begin) >> 2;
        if (count != 0)
        {
            Renderer::ObjectNodeLightReference *ref = group->SlotAt(0)->light.Get();
            ObjectNodeLightProbe *node = reinterpret_cast<ObjectNodeLightProbe *>(ref->unk18);
            if (GetLightKind(reinterpret_cast<ILight *>(reinterpret_cast<char *>(node) + sizeof(ObjectNode))) == 3)
            {
                SpeedTree::SetShaderMatrices(node->GetIrradianceRed(), node->GetIrradianceGreen(),
                                             node->GetIrradianceBlue());
            }
        }
        else
        {
            Math::Matrix4x4f zero;
            zero = *static_cast<Math::Matrix4x4f *>(Math::Matrix4x4f::GetZero());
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
SpeedTreeForest::ModelGroup *SpeedTreeForest::GetModelGroupAt(unsigned index)
{
    if (index >= modelGroups.InlineSize())
        return 0;
    return modelGroups[index];
}

// FUNCTION: 0x005328A0
bool SpeedTreeForest::HasNoInstances()
{
    unsigned int index = 0;
    unsigned int count = GetModelGroupCount();
    if (count > 0)
    {
        do
        {
            ModelGroup *g = GetModelGroupAt(index);
            if (g != 0)
            {
                if (!g->instances.empty())
                    return false;
            }
            index = index + 1;
            count = GetModelGroupCount();
        } while (index < count);
    }
    return true;
}

// FUNCTION: 0x005328E0
void SpeedTreeForest::RemakeBounds()
{
    float hi = 1000000.0f;
    float lo = -1000000.0f;
    cameraBounds_4A0.min.x = hi;
    Math::AABB *box = &cameraBounds_4A0;
    box->min.y = hi;
    box->min.z = hi;
    box->UpdateCenter();
    box->max.x = lo;
    box->max.y = lo;
    box->max.z = lo;
    box->UpdateCenter();

    for (unsigned int i = 0; i < modelGroups.size(); ++i)
    {
        SpeedTreeForest::ModelGroup *grp = *modelGroups.GetOrDefault(i);
        // VC8 vector storage: first and last follow the container proxy.
        for (unsigned int j = 0; j < grp->instances.size(); ++j)
        {
            GrowBoundsByInstance(*grp->instances.GetOrDefault(j));
        }
    }
}

// FUNCTION: 0x00532A50
__declspec(noinline) void SpeedTreeForest::DrawBillboards(void *context, bool perFrame)
{
    if (g_captureMovie)
    {
        return;
    }
    if (g_inUmbraDepthPass)
    {
        return;
    }
    if (this->sink == 0)
    {
        return;
    }
    int count = 0;
    if (perFrame)
    {
        for (unsigned int i = 0; i < GetModelGroupCount(); ++i)
        {
            ModelGroup *g = GetModelGroupAt(i);
            if (g->model->d58 == 0)
            {
                count += g->thirdList.InlineSize();
            }
        }
        if (count > 0)
        {
            D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
            Graphics::GraphicsDriver *dev = mgr->GetCurrentDriver();
            if (this->billboardIndexStream != 0)
            {
                unsigned short *out = (unsigned short *)dev->LockBuffer(this->billboardIndexStream, 0, count * 12, 1);
                int ib = reinterpret_cast<int>(dev->LockBuffer(this->billboardVertexStream, 0, 0, 1));
                for (unsigned int k = 0; k < GetModelGroupCount(); ++k)
                {
                    ModelGroup *g = GetModelGroupAt(k);
                    if (g->model->d58 == 0)
                    {
                        GraphicsStructures::SpeedTreeInstance **begin;
                        GraphicsStructures::SpeedTreeInstance **end;
                        g->thirdList.GetRange(&begin, &end);

                        GraphicsStructures::SpeedTreeInstance **pEnd = end;
                        while (begin < pEnd)
                        {
                            unsigned short v = (*begin)->billboardId;
                            *out++ = v;
                            *out++ = v + 1;
                            *out++ = v + 2;
                            *out++ = v;
                            *out++ = v + 2;
                            *out++ = v + 3;
                            (*begin)->WriteBillboardLod(reinterpret_cast<void *>(static_cast<unsigned>(v) * 0x50 + ib));
                            ++begin;
                        }
                    }
                }
                dev->UnlockBuffer(this->billboardVertexStream);
                dev->UnlockBuffer(this->billboardIndexStream);
            }
        }
    }
    else
    {
        count = this->staticBillboardCount;
    }
    if (0 < count)
    {
        sink->SetElementCount(count * 6);
        billboardMaterial->Render(sink, context, reinterpret_cast<void *>(1));
    }
}

// FUNCTION: 0x00532C70
void SpeedTreeForest::FillStaticBillboards(void *vertices, void *indices)
{
    int total = 0;
    unsigned int index = 0;
    if (GetModelGroupCount() > 0)
    {
        do
        {
            ModelGroup *g = GetModelGroupAt(index);
            if (g->model->d58 == 0)
            {
                int n = g->instances.size();
                total += n;
            }
            ++index;
        } while (index < GetModelGroupCount());
    }
    staticBillboardCount = 0;
    if (total > 0)
    {
        unsigned short id = 0;
        unsigned int local8 = 0;
        if (GetModelGroupCount() > 0)
        {
            unsigned short *puVar6 = (unsigned short *)indices;
            BillboardVertex *out = (BillboardVertex *)vertices;
            do
            {
                ModelGroup *g = GetModelGroupAt(local8);
                if (g->model->d58 == 0)
                {
                    g->instances.GetRange((SpeedTreeInstance ***)&indices, (SpeedTreeInstance ***)&vertices);
                    if ((char *)indices < (char *)vertices)
                    {
                        do
                        {
                            unsigned short uVar5 = (unsigned short)(id + 2);
                            SpeedTreeInstance *inst = *(SpeedTreeInstance **)(void *volatile &)indices;
                            inst->BuildBillboardData(out, id);
                            *puVar6++ = id;
                            *puVar6++ = (unsigned short)(id + 1);
                            *puVar6++ = uVar5;
                            *puVar6++ = id;
                            *puVar6++ = uVar5;
                            *puVar6++ = uVar5 + 1;
                            out[0].attributes[1].w = 1.0f;
                            out[1].attributes[1].w = 1.0f;
                            out[2].attributes[1].w = 1.0f;
                            out[3].attributes[1].w = 1.0f;
                            staticBillboardCount = staticBillboardCount + 1;
                            indices = (char *)indices + 4;
                            id = id + 4;
                            out += 4;
                        } while ((char *)indices < (char *)vertices);
                    }
                }
                ++local8;
            } while (local8 < GetModelGroupCount());
        }
    }
}

// FUNCTION: 0x00533050
void *SpeedTreeForest::GetName()
{
    return &name;
}

// FUNCTION: 0x00533080
void SpeedTreeForest::SetStaticBillboards(bool enable)
{
    if (this->sink != 0)
    {
        if (this->staticBillboardsEnabled != enable)
        {
            this->staticBillboardsEnabled = enable;
            if (enable)
            {
                Graphics::GraphicsDriver *drv = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
                void *indices = drv->LockBuffer(this->billboardIndexStream, 0, 0, 1);
                void *vertices = drv->LockBuffer(this->billboardVertexStream, 0, 0, 1);
                this->FillStaticBillboards(vertices, indices);
                drv->UnlockBuffer(this->billboardVertexStream);
                drv->UnlockBuffer(this->billboardIndexStream);
                this->sink->SetElementCount(this->staticBillboardCount * 6);
            }
        }
    }
}

// FUNCTION: 0x00533360
bool SpeedTreeForest::TryDrawStaticBillboards(void *context)
{
    if (g_captureMovie != 0 || this->drawDisabled != 0)
        return false;
    if (this->allBillboards == 0)
    {
        float d = this->cameraBounds_4A0.DistanceSquared(&g_speedTreeCameraPosition);
        this->SetStaticBillboards(d > 0.0f);
        if (this->allBillboards == 0 && !this->staticBillboardsEnabled)
            return false;
    }
    this->DrawBillboards(context, false);
    return true;
}

// FUNCTION: 0x005333D0
void SpeedTreeForest::DrawModels(void *context)
{
    UpdateLightProbe();
    if (!(g_cutoffFade < 1.0f && isPlainForest == 0))
    {
        unsigned int i;
        unsigned int count = modelGroups.size();
        ModelGroup **p = GetData(modelGroups);
        for (i = 0; i < count; ++i)
        {
            if (p[i]->anyVisible)
                DrawModelGroup(context, p[i], 4);
        }
        for (i = 0; i < count; ++i)
        {
            if (p[i]->anyVisible)
                DrawModelGroup(context, p[i], 8);
        }
        for (i = 0; i < count; ++i)
        {
            if (p[i]->anyVisible)
                DrawModelGroup(context, p[i], 2);
        }
        for (i = 0; i < count; ++i)
        {
            if (p[i]->anyVisible)
                DrawModelGroup(context, p[i], 1);
        }
    }
    DrawBillboards(context, true);
}

// FUNCTION: 0x00535E60
void SpeedTreeForest::DeleteAllInstances()
{
    unsigned count = modelGroups.InlineSize();
    ECBase::ECDynArray<ModelGroup *> *vec = &modelGroups;
    unsigned i = 0;
    if (count > 0)
    {
        do
        {
            (*vec)[i]->instances.DeleteAll(false);
            ++i;
        } while (i < count);
    }
    vec->DeleteAll(false);
    lastGroup = 0;
}

// FUNCTION: 0x00535ED0
SpeedTreeForest::ModelGroup *SpeedTreeForest::GetModelGroup(SpeedTreeModel *model)
{
    if (lastGroup && lastGroup->model == model)
        return lastGroup;

    unsigned count = modelGroups.size();
    ModelGroup **groups = modelGroups.Begin();
    for (unsigned i = 0; i < count; ++i)
    {
        if (groups[i]->model == model)
        {
            lastGroup = groups[i];
            return lastGroup;
        }
    }

    ModelGroup *group = new ModelGroup;
    RegisterGroup(group, model, group + 0);
    return group;
}

// FUNCTION: 0x00536010
void SpeedTreeForest::UpdateGroupLods(ModelGroup *batch)
{
    unsigned int count = batch->instances.size();
    SpeedTreeInstance **data = GetData(batch->instances);
    ECBase::ECDynArray<SpeedTreeInstance *> &billboards = batch->thirdList;
    billboards.Clear(false);
    ECBase::ECDynArray<SpeedTreeInstance *> &models = batch->pendingInstances;
    models.Clear(false);
    batch->anyVisible = 1;
    float factor = SpeedTree::s_lodFactorSquared;
    char cap = g_captureMovie;
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            SpeedTreeInstance *inst = data[i];
            SpeedTreeInstance *const entry = inst;
            inst->SetVisible(true);
            if (inst->IsActive())
            {
                float nearD, farD;
                if (cap == 0)
                {
                    nearD = inst->nearDistanceSquared * factor;
                    farD = inst->farDistanceSquared * factor;
                }
                else
                {
                    nearD = SpeedTree::s_lodFactorSquared * SpeedTree::s_lodNearDistanceSq;
                    farD = SpeedTree::s_lodFactorSquared * SpeedTree::s_lodFarDistanceSq;
                }
                Math::Vector4f diff;
                diff.v = _mm_sub_ps(g_speedTreeCameraPosition.v, inst->position.v);
                float d = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
                inst->SetLod(1.0f - SPEEDTREE_LOD_MIN(SPEEDTREE_LOD_MAX((d - nearD) / (farD - nearD), 0.0), 1.0));
                if (!(fabsf(inst->lod) < 0.001f))
                {
                    models.push_back(entry);
                }
                if (inst->drawBillboard != 0)
                {
                    billboards.push_back(entry);
                }
            }
            ++i;
        } while (i < count);
    }
}

#undef SPEEDTREE_LOD_MIN
#undef SPEEDTREE_LOD_MAX

// FUNCTION: 0x00536200
bool SpeedTreeForest::Cull(Renderer::ICuller *culler)
{
    float radius = bounds.radius;
    if (!culler->TestSphere((float *)&bounds.center, radius))
    {
        return false;
    }

    unsigned outer = modelGroups.size();
    ModelGroup **groups = GetData(modelGroups);
    bool any = false;
    bool fade;
    if (!(g_cutoffFade < 1.0f) || isPlainForest != 0)
        fade = false;
    else
        fade = true;
    for (unsigned i = 0; i < outer; ++i)
    {
        ModelGroup *group = groups[i];
        unsigned inner = group->instances.size();
        SpeedTreeInstance **items = GetData(group->instances);
        groups[i]->anyVisible = 0;
        for (unsigned j = 0; j < inner; ++j)
        {
            if (items[j]->IsActive())
            {
                const Math::Vector4f *center = (const Math::Vector4f *)&items[j]->sphereCenter;
                float r = items[j]->size;
                if (culler->TestSphere((float *)center, r))
                {
                    SpeedTreeInstance *instance = items[j];
                    instance->SetVisible(true);
                    if (fade)
                    {
                        g_fadedTreeInstances.Add(instance);
                    }
                    groups[i]->anyVisible = 1;
                    any = true;
                }
                else
                    items[j]->SetVisible(false);
            }
        }
    }
    return any;
}

// FUNCTION: 0x00536390
void SpeedTreeForest::UpdateLods()
{
    ModelGroup *batch;
    unsigned int i;
    unsigned int n = modelGroups.size();
    ModelGroup **arr = GetData(modelGroups);
    this->drawFlags &= 0xfffffffd;
    bool allEmpty = true;
    for (i = 0; i < n; ++i)
    {
        batch = arr[i];
        UpdateGroupLods(batch);
        if (!batch->pendingInstances.empty())
            allEmpty = false;
    }
    if (!allEmpty)
        return;
    this->drawFlags |= 2;
}

// FUNCTION: 0x00536430
void SpeedTreeForest::UpdateVisibility()
{
    static Renderer::ICuller *s_shadowCuller;
    Renderer::ICameraInternal *camera = g_speedTreeCamera;
    this->drawFlags &= ~4u;
    unsigned int flags = this->drawFlags;
    if (camera != 0)
    {
        Renderer::ICuller *c = this->culler;
        if (g_shadowPartitionActive != 0)
            c = s_shadowCuller;
        if (c != 0 && (flags & 2) == 0)
        {
            c->SetCamera(camera);
            if (this->Cull(c))
                this->drawFlags |= 4;
            this->culler->vf04();
            return;
        }
        this->drawFlags = flags | 4;
    }
}

// FUNCTION: 0x005370A0
void SpeedTreeForest::AddInstance(GraphicsStructures::SpeedTreeInstance *__restrict instance)
{
    SpeedTreeInstance *const *__restrict entry = &instance;
    SpeedTreeInstance *tree = instance;
    if (tree)
    {
        GrowBoundsByInstance(tree);
        SpeedTreeModel *model = tree->model;
        ModelGroup *group = GetModelGroup(model);
        group->instances.push_back(*entry);
        _ReadWriteBarrier();
    }
}

// FUNCTION: 0x005370D0
void SpeedTreeForest::Render(void *renderContext)
{
    if (g_inUmbraDepthPass == 0 || (g_depthPassColorWrite != 0 && this->allBillboards == 0))
    {
        if (!this->TryDrawStaticBillboards(renderContext))
        {
            this->UpdateCameraMoved();
            this->UpdateLods();
            this->UpdateVisibility();
            if ((this->drawFlags & 4) != 0 && g_shadowPartitionActive == 0)
                this->DrawModels(renderContext);
        }
    }
}

} // namespace GraphicsStructures

static __forceinline void SetMin(Math::AABB &box, float v)
{
    box.min.x = v;
    box.min.y = v;
    box.min.z = v;
    box.UpdateCenter();
}
static __forceinline void SetMax(Math::AABB &box, float v)
{
    box.max.x = v;
    box.max.y = v;
    box.max.z = v;
    box.UpdateCenter();
}

// FUNCTION: 0x00535BB0
GraphicsStructures::SpeedTreeForest::SpeedTreeForest(const ECBase::ECString &n, bool plainForest)
    : isPlainForest(plainForest), allBillboards(false), drawDisabled(false), staticBillboardCount(0),
      staticBillboardsEnabled(false), modelGroups(0), drawFlags(0), lastGroup(0), cameraPos(0, 0, 0), culler(0),
      stamp350(0), billboardVertexStream(0), billboardIndexStream(0), sink(0), billboardVertexStride(0),
      billboardMaterial(0), billboardVertexDeclaration(0)
{
    SetMin(cameraBounds, 1000000.0f);
    SetMax(cameraBounds, -1000000.0f);
    SetMin(cameraBounds_4A0, 1000000.0f);
    SetMax(cameraBounds_4A0, -1000000.0f);
    name = n;
    matA = *static_cast<Math::Matrix4x4f *>(Math::Matrix4x4f::GetIdentity());
    matB = *static_cast<Math::Matrix4x4f *>(Math::Matrix4x4f::GetIdentity());
    Math::Vector4f zero(0, 0, 0);
    cameraPos.v = zero.v;
    culler = static_cast<Renderer::ICuller *>(Renderer::ICuller::Create(0));
}

inline Math::CollisionObject::~CollisionObject()
{
}

inline Math::Sphere::~Sphere()
{
}

// FUNCTION: 0x00532EF0
GraphicsStructures::SpeedTreeForest::~SpeedTreeForest()
{
    if (culler != 0)
    {
        delete culler;
    }
    culler = 0;
    if (billboardMaterial != 0)
    {
        delete billboardMaterial;
    }
    VertexElement *declaration = billboardVertexDeclaration;
    billboardMaterial = 0;
    if (declaration != 0)
    {
        delete declaration;
        billboardVertexDeclaration = 0;
    }

    Graphics::GraphicsDriver *driver = Graphics::GetSubmitDriver();
    if (billboardVertexStream != 0)
    {
        driver->DestroyStream(billboardVertexStream);
        billboardVertexStream = 0;
    }
    if (billboardIndexStream != 0)
    {
        driver->DestroyStream(billboardIndexStream);
        billboardIndexStream = 0;
    }
    if (sink != 0)
    {
        driver->DestroyBatch(sink);
        sink = 0;
    }
}

namespace SpeedTree
{
extern Math::VectorUA4f CameraAngles; // 0x00C31708
}
namespace GraphicsStructures
{
unsigned int __cdecl GetVertexStride(VertexElement *elements); // 0x0053AFF0
static __forceinline void *ParameterName(const ECBase::ECString &name)
{
    return const_cast<ECBase::ECString *>(&name);
}

// FUNCTION: 0x00534230
void SpeedTreeForest::BuildBillboards(bool all)
{
    allBillboards = all;
    if (GetModelGroupCount() == 0)
    {
        return;
    }
    unsigned int count = 0;
    for (unsigned int i = 0; i < GetModelGroupCount(); ++i)
    {
        ModelGroup *group = GetModelGroupAt(i);
        if (!group->model->d58)
        {
            count += group->instances.InlineSize();
        }
    }
    if (count == 0)
    {
        return;
    }
    billboardVertexDeclaration = new VertexElement[6];
    billboardVertexDeclaration[0].type = 3;
    billboardVertexDeclaration[0].usage = 0;
    billboardVertexDeclaration[0].method = 0;
    billboardVertexDeclaration[0].offset = 0;
    billboardVertexDeclaration[0].stream = 0;
    billboardVertexDeclaration[0].usageIndex = 0;
    billboardVertexDeclaration[1].type = 3;
    billboardVertexDeclaration[1].usage = 5;
    billboardVertexDeclaration[1].method = 0;
    billboardVertexDeclaration[1].offset = 16;
    billboardVertexDeclaration[1].stream = 0;
    billboardVertexDeclaration[1].usageIndex = 0;
    billboardVertexDeclaration[2].type = 3;
    billboardVertexDeclaration[2].usage = 5;
    billboardVertexDeclaration[2].method = 0;
    billboardVertexDeclaration[2].offset = 32;
    billboardVertexDeclaration[2].stream = 0;
    billboardVertexDeclaration[2].usageIndex = 1;
    billboardVertexDeclaration[3].type = 3;
    billboardVertexDeclaration[3].usage = 5;
    billboardVertexDeclaration[3].method = 0;
    billboardVertexDeclaration[3].offset = 48;
    billboardVertexDeclaration[3].stream = 0;
    billboardVertexDeclaration[3].usageIndex = 2;
    billboardVertexDeclaration[4].type = 3;
    billboardVertexDeclaration[4].usage = 5;
    billboardVertexDeclaration[4].method = 0;
    billboardVertexDeclaration[4].offset = 64;
    billboardVertexDeclaration[4].stream = 0;
    billboardVertexDeclaration[4].usageIndex = 3;
    billboardVertexDeclaration[5].stream = -1;
    billboardVertexStride = GetVertexStride(billboardVertexDeclaration);

    ModelGroup *first = GetModelGroupAt(0);
    Graphics::MaterialObjectManager *manager = Graphics::MaterialObjectManager::Get();
    if (billboardMaterial)
    {
        delete billboardMaterial;
    }
    billboardMaterial =
        static_cast<Graphics::MaterialObjectInstance *>(manager->CreateInstance(ParameterName(L"SPT_Billboards0")));
    if (!billboardMaterial)
    {
        return;
    }
    SpeedTreeModel *model = first->model;
    billboardMaterial->SetParameter(L"g_vLightDiffuse", *reinterpret_cast<Math::VectorUA4f *>(model->lightDiffuse),
                                    true);
    billboardMaterial->SetParameter(L"g_vCameraAngles", SpeedTree::CameraAngles, true);
    billboardMaterial->SetParameter(L"g_vLightDir", *reinterpret_cast<Math::VectorUA4f *>(model->lightDirection), true);
    billboardMaterial->SetMatrixParameter(ParameterName(L"g_amBBNormals"), model->billboardNormals, true);
    billboardMaterial->SetMatrixParameter(ParameterName(L"g_amBBBinormals"), model->billboardBinormals, true);
    billboardMaterial->SetMatrixParameter(ParameterName(L"g_amBBTangents"), model->billboardTangents, true);
    billboardMaterial->SetVector4ArrayParameter(ParameterName(L"g_v360TexCoords"), &model->library->billboardTexCoords,
                                                true);
    void *irradiance = &modelGroups[0]->model->irradianceParams;
    billboardMaterial->SetVector4ArrayParameter(ParameterName(L"g_mIrradianceParams"), irradiance, true);
    CSpeedTreeRT::SMapBank maps;
    first->model->GetMapBank(maps);

    ECBase::ECString diffuse(maps.billboardMaps[0]);
    String::StripPathAndExtension(&diffuse);
    if (diffuse.size())
    {
        billboardMaterial->SetTextureParameter(L"smpDiffuseMap", diffuse);
    }
    ECBase::ECString normal(maps.billboardMaps[2]);
    String::StripPathAndExtension(&normal);
    if (normal.size())
    {
        billboardMaterial->SetTextureParameter(L"smpNormalMap", normal);
    }
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    if (billboardVertexStream)
    {
        Graphics::GraphicsDriver *submit = Graphics::GetSubmitDriver();
        submit->DestroyStream(billboardVertexStream);
    }
    if (billboardIndexStream)
    {
        Graphics::GraphicsDriver *submit = Graphics::GetSubmitDriver();
        submit->DestroyStream(billboardIndexStream);
    }
    if (sink)
    {
        Graphics::GraphicsDriver *submit = Graphics::GetSubmitDriver();
        submit->DestroyBatch(sink);
    }
    unsigned int vertexCount = count * 4;
    unsigned int indexCount = count * 6;
    unsigned short *indices = new unsigned short[indexCount];
    BillboardVertex *vertices = new BillboardVertex[vertexCount];
    FillStaticBillboards(vertices, indices);
    billboardVertexStream = driver->CreateVertexStream(vertices, billboardVertexStride * vertexCount, 3, 1, 0, 0);
    if (!billboardVertexStream)
    {
        delete[] vertices;
        delete[] indices;
        return;
    }
    billboardIndexStream = driver->CreateIndexStream(indices, indexCount * 2, 3, 0);
    if (!billboardIndexStream)
    {
        Graphics::GraphicsDriver *submit = Graphics::GetSubmitDriver();
        submit->DestroyStream(billboardVertexStream);
        billboardVertexStream = 0;
        delete[] vertices;
        delete[] indices;
        return;
    }
    Renderer::VertexStreamEntry stream;
    stream.unk8 = 0;
    stream.offset = 0;
    stream.stride = billboardVertexStride;
    stream.stream = billboardVertexStream;
    ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
    streams.push_back(stream);
    sink = driver->CreateIndexedBatch(billboardIndexStream, &streams, indexCount, 0, 0, 0, 0,
                                      billboardVertexDeclaration, vertexCount, 0, 0);
    sink->SetElementCount(staticBillboardCount * 6);
    delete[] vertices;
    delete[] indices;
}

} // namespace GraphicsStructures

// FUNCTION: 0x00533030
float *GraphicsStructures::SpeedTreeForest::GetWorldMatrix()
{
    return (float *)&matA;
}

// FUNCTION: 0x00571510
float *GraphicsStructures::SpeedTreeForest::GetModelWorldMatrix()
{
    return (float *)&matB;
}
