// The original translation unit of the object 0x00466820..0x00468250 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Renderer/EclipseUmbraScene.h"
#include "Renderer/EclipseUmbraCommander.h"
#include "Renderer/ICameraInternal.h"
#include "Renderer/IPartitionUmbraCommander.h"
#include "Renderer/OrthogonalCamera.h"
#include "Renderer/ShadowMaps.h"
#include "Umbra/Camera.h"
#include "Umbra/Cell.h"
#include "Umbra/OBBModel.h"
#include "Umbra/ReferenceCount.h"
#include "Umbra/SphereModel.h"
#include "Math/AABB.h"
#include "Math/Matrix4x4f.h"
#include "Math/Sphere.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterGroup.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "GraphicsStructures/SpeedTreeForest.h"
#include "ECBase/ECList.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics.h"
#include "Graphics/MaterialObjectInstance.h"
#include <d3d9.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

typedef ECBase::ECList<GraphicsStructures::Object *> SceneObjectList;

typedef ECBase::ECDynArray<Graphics::IRenderableNode *> RenderableNodes;

// These template members are called out of line in the executable.
template <> std::pair<std::list<GraphicsStructures::Object *>::iterator, bool>::pair();

template <>
__declspec(noalias) void RenderableNodes::GetRange(Graphics::IRenderableNode ***first,
                                                   Graphics::IRenderableNode ***last);

template <> bool std::vector<Graphics::IRenderableNode *>::empty() const;

template <> RenderableNodes::size_type std::vector<Graphics::IRenderableNode *>::size() const;

template <> ECBase::ECDynArray<void *>::ECDynArray(unsigned int count);

template <> ECBase::ECDynArray<GraphicsStructures::ObjectNodeEmitter *>::ECDynArray(unsigned int count);

template <> __declspec(nothrow) ECBase::ECDynArray<void *>::~ECDynArray();

template <> __declspec(nothrow) ECBase::ECDynArray<GraphicsStructures::ObjectNodeEmitter *>::~ECDynArray();

extern Eclipse::IGraphicsInternal *g_graphics;

extern const double DAT_00AE7D48;

float g_cutoffFade;

inline Math::CollisionObject::~CollisionObject()
{
}

inline void *Math::CollisionObject::operator=(void *source)
{
    const CollisionObject *src = static_cast<const CollisionObject *>(source);
    __m128 *m = reinterpret_cast<__m128 *>(matrices);
    const __m128 *sm = reinterpret_cast<const __m128 *>(src->matrices);
    m[0] = sm[0];
    m[1] = sm[1];
    m[2] = sm[2];
    m[3] = sm[3];
    m[4] = sm[4];
    m[5] = sm[5];
    m[6] = sm[6];
    m[7] = sm[7];
    m[8] = sm[8];
    m[9] = sm[9];
    m[10] = sm[10];
    m[11] = sm[11];
    m[12] = sm[12];
    m[13] = sm[13];
    m[14] = sm[14];
    m[15] = sm[15];
    return this;
}

inline void *Math::AABB::operator=(void *source)
{
    const Math::AABB *s = static_cast<const Math::AABB *>(source);
    CollisionObject::operator=(source);
    min.v = s->min.v;
    max.v = s->max.v;
    center.v = s->center.v;
    return this;
}

inline Math::Sphere::~Sphere()
{
}

namespace SpeedTree
{
void SetCameraAndLodFactor(Renderer::ICameraInternal *camera);

}

namespace Renderer
{
unsigned __int64 EclipseUmbraScene::s_nonOpaquePassMask;

static __forceinline SceneObjectList *GetSceneObjects(Graphics::ISceneInstance *scene)
{
    // ISceneInstance::GetObjects is folded with this address accessor.
    return reinterpret_cast<SceneObjectList *>(reinterpret_cast<Stub *>(scene)->GetAddress_0x90());
}

static __forceinline void SetRenderableFlags(Graphics::IRenderableNode *node, unsigned int flags)
{
    unsigned int oldFlags = node->flags;
    node->flags = flags;
    if (flags != oldFlags)
    {
        node->SyncUmbraProperties(oldFlags);
    }
}

// FUNCTION: 0x00466820
void EclipseUmbraScene::ClearObjectVisibleFlag(Graphics::IBaseObject *object)
{
    object->ClearFlagBits(0x20);
}

// FUNCTION: 0x00466840
void EclipseUmbraScene::ReleaseUmbraBinding(UmbraBinding *binding)
{
    if (binding != 0)
    {
        Umbra::ReferenceCount *ref = binding->ref4;
        if (ref != 0)
        {
            void *user = ref->getUserPointer();
            if (user != 0)
            {
                ::operator delete(user);
            }
            ref->release();
            binding->ref4 = 0;
        }
    }
}

// FUNCTION: 0x00466880
void EclipseUmbraScene::BuildSceneDatabase()
{
    class NullCommander : public Umbra::Commander
    {
      public:
        virtual void command(unsigned int)
        {
        }
    } commander;

    Eclipse::IGraphicsInternal *graphics = g_graphics;
    camera->setParameters(graphics->vf40(), g_graphics->GetFrequency(), 3, 1.0f, 1.0f);
    camera->resolveVisibility(&commander, 1, 0.0f);
}

// The local class's destructor, out of line: a jump into the imported Umbra::Commander::~Commander.
// FUNCTION: 0x004662A0 NullCommander::~NullCommander

// FUNCTION: 0x00466930
bool EclipseUmbraScene::ApplyCutoffToMesh(GraphicsStructures::ObjectNodeMesh *meshNode)
{
    __assume(meshNode != 0);
    Graphics::IRenderableNode *node = meshNode;
    Graphics::MaterialObjectInstance *material =
        static_cast<Graphics::MaterialObjectInstance *>(node->GetMaterialInstance());
    Graphics::MaterialStateOverride *overrideState = &material->stateOverride;
    SetRenderableFlags(node, node->flags & ~1u);
    if (cutoff >= 1.0f)
    {
        return false;
    }
    if (cutoff <= 0.0f)
    {
        SetRenderableFlags(node, node->flags | 1u);
        return true;
    }
    if (!overrideState->SetMaterialOpacity(0, cutoff))
    {
        if (!overrideState->IsIdle())
        {
            return false;
        }
        overrideState->Reset(0);
        overrideState->AddState(0xb, 1);
        overrideState->AddState(5, 0xc);
        overrideState->AddState(6, 0xd);
        overrideState->SetMaterialOpacity(0, cutoff);
    }
    SetRenderableFlags(node, node->flags | 1u);
    return false;
}

static __forceinline void SetSceneRow(Math::Matrix4x4f &matrix, unsigned row, float x, float y, float z, float w)
{
    Math::Vector4f values(x, y, z, w);
    matrix.SetRow(row, &values.x);
}

static __forceinline float ProjectionSpan(const Math::Matrix4x4f &projection, float nearPlane,
                                          float Math::Matrix4x4f::*axisScale)
{
    return (nearPlane + nearPlane) / (projection.*axisScale);
}

// FUNCTION: 0x00466A20
void EclipseUmbraScene::UpdateUmbraCamera(ICameraInternal *cam)
{
    Vector3f forward(0, 0, 0);
    cam->GetForward(&forward.x);
    Vector3f up(0, 0, 0);
    cam->GetUp(&up.x);
    Vector3f position(0, 0, 0);
    cam->GetPosition(&position.x);
    Vector3f f = Vector3::Normalized(forward);
    Vector3f r = Vector3::Normalized(up.Cross(f));
    Vector3f u = f.Cross(r);
    Math::Matrix4x4f inverse;
    Math::Matrix4x4f matrix;
    SetSceneRow(matrix, 0, r.x, u.x, f.x, 0);
    SetSceneRow(matrix, 1, r.y, u.y, f.y, 0);
    SetSceneRow(matrix, 2, r.z, u.z, f.z, 0);
    Vector3f translation(-position.Dot(r), -position.Dot(u), -position.Dot(f));
    SetSceneRow(matrix, 3, translation.x, translation.y, translation.z, 1);
    {
        Math::Matrix4x4f copy;
        memcpy(copy.m, matrix.m, sizeof(copy.m));
        _ReadWriteBarrier();
        // The x86 inverse entry receives the scene in ECX and only uses its two matrix buffers.
        typedef void (EclipseUmbraScene::*InvertMatrices)(float *, float *);
        const InvertMatrices invert = reinterpret_cast<InvertMatrices>(&Math::Matrix4x4f::Inverse);
        (this->*invert)(inverse.m, copy.m);
        camera->setCameraToCellMatrix(reinterpret_cast<const Umbra::Matrix4x4 &>(inverse));
    }
    float nearPlane = cam->GetNear() < 9.999999747378752e-05 ? 0.0001f : cam->GetNear();
    float farPlane = cam->GetFar() < DAT_00AE7D48 ? 10.0f : cam->GetFar();
    float width = ProjectionSpan(cam->GetProjectionMatrix(), nearPlane, &Math::Matrix4x4f::m00);
    float height = ProjectionSpan(cam->GetProjectionMatrix(), nearPlane, &Math::Matrix4x4f::m11);
    Umbra::Frustum frustum;
    if (cam->IsOrthogonal())
    {
        OrthogonalCamera *orthogonal = cam->AsOrthogonalCamera();
        frustum.ortho = 1;
        frustum.left = orthogonal->left;
        frustum.right = orthogonal->right;
        frustum.top = orthogonal->bottom;
        frustum.bottom = orthogonal->top;
        frustum.farPlane = (float)fabs(orthogonal->farDistance);
        frustum.nearPlane = (float)fabs(orthogonal->nearDistance);
    }
    else
    {
        frustum.ortho = 0;
        frustum.left = (float)(-width * 0.5);
        frustum.right = (float)(width * 0.5);
        frustum.top = (float)(height * 0.5);
        frustum.bottom = (float)(-height * 0.5);
        frustum.nearPlane = nearPlane;
        frustum.farPlane = farPlane;
    }
    camera->setFrustum(frustum);
    int flags = 0;
    if (g_rendererSceneEnabled)
        flags = 3;
    Eclipse::IGraphicsInternal *graphics = g_graphics;
    camera->setParameters(graphics->vf40(), g_graphics->GetFrequency(), flags, 1.0f, 1.0f);
}

// FUNCTION: 0x00466EB0
Umbra::OBBModel *EclipseUmbraScene::CreateObbModel(const Math::AABB &bounds)
{
    Vector3 lowerBound(bounds.min.x, bounds.min.y, bounds.min.z);
    Vector3 upperBound(bounds.max.x, bounds.max.y, bounds.max.z);
    return Umbra::OBBModel::create(reinterpret_cast<const Umbra::Vector3 &>(lowerBound),
                                   reinterpret_cast<const Umbra::Vector3 &>(upperBound));
}

// FUNCTION: 0x00466F40
bool EclipseUmbraScene::ApplyCutoffToNode(Graphics::IRenderableNode *node)
{
    using namespace GraphicsStructures;
    Graphics::IRenderableNode *renderable = node;
    if (renderable->GetMaterialInstance() != 0)
    {
        int kind = renderable->GetKind();
        if (kind == 1)
        {
            ObjectNodeMesh *mesh = reinterpret_cast<ObjectNodeMesh *>(reinterpret_cast<char *>(node) - 0x180);
            if (mesh->GetByte1C9())
            {
                return ApplyCutoffToMesh(mesh);
            }
        }
        else if (kind == 6 || kind == 7 || kind == 0x13 || kind == 0x14)
        {
            ObjectNodeEmitter *emitter = reinterpret_cast<ObjectNodeEmitter *>(reinterpret_cast<char *>(node) - 0x180);
            Object *owner = emitter->owner;
            __assume(owner != 0);
            if (static_cast<Graphics::IBaseObject *>(owner)->GetFlags() & 8)
            {
                emitter->opacity = cutoff;
            }
        }
        else if (kind == 0x16)
        {
            ObjectNodeEmitterGroup *group =
                reinterpret_cast<ObjectNodeEmitterGroup *>(reinterpret_cast<char *>(node) - 0x180);
            Object *owner = group->owner;
            __assume(owner != 0);
            if (static_cast<Graphics::IBaseObject *>(owner)->GetFlags() & 8)
            {
                group->SetEmitterCutoffOpacity(cutoff);
                return false;
            }
        }
    }
    return false;
}

static __forceinline void ClearList(EclipseUmbraScene *scene, SceneObjectList *list, SceneObjectList::Cursor *cursor,
                                    GraphicsStructures::Object **object)
{
    for (;;)
    {
        if (!*object)
            return;
        scene->ClearObjectVisibleFlag(static_cast<Graphics::IBaseObject *>(*object));
        if (*(object = list->GetNext_0xC(cursor)))
            continue;
        break;
    }
}

// FUNCTION: 0x00467000
void EclipseUmbraScene::ClearObjectsVisibleFlag()
{
    SceneObjectList *list = GetSceneObjects(scene);
    SceneObjectList::Cursor cursor;
    GraphicsStructures::Object **object = list->GetFirst(&cursor);
    ClearList(this, list, &cursor, object);
}

// FUNCTION: 0x00467050
void EclipseUmbraScene::ResolveVisibilityAndDraw(ICameraInternal *view)
{
    if (renderingSuspended != 1)
    {
        viewCamera = view;
        SpeedTree::SetCameraAndLodFactor(view);
        view->GetPosition(&viewPosition.x);
        ClearObjectsVisibleFlag();
        UpdateUmbraCamera(view);
        camera->resolveVisibility(umbraCommander, 1, 0.0f);
        if (ShadowMaps::IsEnabled())
            ShadowMaps::UpdatePartitionCells(shadowCell);
        umbraCommander->DrawVisibleOnDirectDriver();
    }
}

// FUNCTION: 0x004670C0
void EclipseUmbraScene::SetCutoff(float value, bool force)
{
    g_cutoffFade = value;
    if (!cutoffEnabled)
    {
        value = 1.0f;
    }
    if (value == cutoff && !force)
    {
        return;
    }
    cutoff = value;
    SceneObjectList *list = GetSceneObjects(scene);
    SceneObjectList::Cursor cursor;
    for (GraphicsStructures::Object *object = *list->GetFirst(&cursor); object != 0;
         object = *list->GetNext_0xC(&cursor))
    {
        Graphics::IRenderableNode **begin;
        Graphics::IRenderableNode **end;
        RenderableNodes *nodes = object->GetRenderableNodes();
        nodes->GetRange(&begin, &end);
        for (; begin < end; ++begin)
        {
            if (ApplyCutoffToNode(*begin))
            {
                SetRenderableFlags(*begin, (*begin)->flags | 0x100);
            }
            else
            {
                SetRenderableFlags(*begin, (*begin)->flags & ~0x100u);
                Graphics::IRenderableNode *node = *begin;
                UmbraBinding *binding = static_cast<UmbraBinding *>(node->umbraBlock);
                if (binding != 0 && binding->enabled)
                {
                    binding->object->set(static_cast<Umbra::Object::Property>(8),
                                         !(node->flags & 1) && !(node->flags & 0x10));
                }
            }
        }
    }
}

// FUNCTION: 0x004671F0
void EclipseUmbraScene::SetMeshObjectsUmbraProperty0(bool value)
{
    SceneObjectList *list = GetSceneObjects(scene);
    SceneObjectList::Cursor cursor;
    for (GraphicsStructures::Object *object = *list->GetFirst(&cursor); object != 0;
         object = *list->GetNext_0xC(&cursor))
    {
        Graphics::IRenderableNode **begin;
        Graphics::IRenderableNode **end;
        Graphics::IRenderable *renderable = object;
        RenderableNodes *nodes = renderable->GetRenderableNodes();
        nodes->GetRange(&begin, &end);
        Graphics::IRenderableNode **it = *static_cast<Graphics::IRenderableNode **volatile *>(&begin);
        Graphics::IRenderableNode **last = *static_cast<Graphics::IRenderableNode **volatile *>(&end);
        if (it < last)
        {
            do
            {
                if ((*it)->GetKind() == 1)
                {
                    GraphicsStructures::ObjectNodeMesh *mesh =
                        *it ? reinterpret_cast<GraphicsStructures::ObjectNodeMesh *>(
                                  reinterpret_cast<char *>(*static_cast<Graphics::IRenderableNode *volatile *>(it)) -
                                  0x180)
                            : 0;
                    if (mesh->GetByte1CA())
                    {
                        UmbraBinding *binding = static_cast<UmbraBinding *>((*it)->umbraBlock);
                        if (binding != 0 && binding->enabled)
                        {
                            binding->object->set(0, value);
                        }
                    }
                }
            } while (++it < last);
            begin = it;
        }
    }
}

// FUNCTION: 0x004672D0
EclipseUmbraScene::~EclipseUmbraScene()
{
    reinterpret_cast<Umbra::ReferenceCount *>(unitSphereModel)->release();
    unitSphereModel = 0;
    reinterpret_cast<Umbra::ReferenceCount *>(camera)->release();
    camera = 0;
    reinterpret_cast<Umbra::ReferenceCount *>(cameraCell)->release();
    cameraCell = 0;
    reinterpret_cast<Umbra::ReferenceCount *>(shadowCell)->release();
    shadowCell = 0;
    reinterpret_cast<Umbra::ReferenceCount *>(unk20)->release();
    EclipseUmbraCommander *commander = umbraCommander;
    unk20 = 0;
    if (commander != 0)
    {
        delete commander;
    }
    umbraCommander = 0;
}

} // namespace Renderer

extern "C" unsigned long __stdcall GetTickCount();

extern float g_emitterLodDistance0[3];

static __forceinline void UpdateEmitterBounds(Umbra::Object *object, Math::AABB &bounds)
{
    const Math::Vector4f &upper = bounds.max;
    const Math::Vector4f &lower = bounds.min;
    if (Vector3::NotEquals(reinterpret_cast<const Vector3 *>(&upper), reinterpret_cast<const Vector3 *>(&lower)))
    {
        object->set(7, false);
        Math::Matrix4x4f matrix;
        memset(&matrix, 0, sizeof(matrix));

        static const volatile float minimumExtent = 0.001f;
        double x = static_cast<float>(upper.x - lower.x);
        double minimum;
        if (x < static_cast<double>(0.001f))
        {
            minimum = minimumExtent;
            matrix.m[0] = static_cast<float>(minimum);
        }
        else
        {
            matrix.m[0] = static_cast<float>(x);
            minimum = minimumExtent;
        }
        double y = static_cast<float>(upper.y - lower.y);
        if (y < static_cast<double>(0.001f))
            matrix.m[5] = static_cast<float>(minimum);
        else
            matrix.m[5] = static_cast<float>(y);
        double z = static_cast<float>(upper.z - lower.z);
        matrix.m[10] = static_cast<float>(z < static_cast<double>(0.001f) ? minimum : z);
        matrix.m[12] = lower.x;
        matrix.m[13] = lower.y;
        matrix.m[14] = lower.z;
        matrix.m[15] = 1.0f;
        object->setObjectToCellMatrix(matrix.m);
    }
}

// FUNCTION: 0x00467380
void Renderer::EclipseUmbraScene::UpdateEmitters()
{
    GraphicsStructures::ObjectNodeEmitter **begin;
    GraphicsStructures::ObjectNodeEmitter **end;
    unsigned long now = GetTickCount();
    unsigned long elapsedTicks = now - unk70;
    const unsigned long &ticks = elapsedTicks;
    double elapsed = static_cast<float>(ticks) * static_cast<double>(0.001f);
    if (elapsed > static_cast<double>(0.1f))
        elapsed = static_cast<double>(0.1f);
    unk70 = now;
    float fadeStep = static_cast<float>(elapsed);
    emitters.GetRange(&begin, &end);
    for (; begin < end; ++begin)
    {
        GraphicsStructures::ObjectNodeEmitter *node = *begin;
        if (node->flags & 0x200)
            continue;
        UmbraBinding *binding = static_cast<UmbraBinding *>(node->umbraBlock);
        Umbra::Object *object = binding->object;
        if (!object)
            continue;
        node->UpdateDistanceFade(fadeStep);
        Math::AABB *bounds;
        if (node->b4ec && (bounds = &node->collision) != 0)
        {
            bool visible = true;
            if (!object->test(7))
            {
                float distanceSquared = bounds->DistanceSquared(&viewPosition);
                int lod = node->index;
                float thresholdSquared = g_emitterLodDistance0[lod] * g_emitterLodDistance0[lod];
                visible = distanceSquared < thresholdSquared;
            }
            if (visible)
            {
                node->FadeIn();
                UpdateEmitterBounds(object, *bounds);
            }
            else
            {
                node->FadeOut();
            }
        }
        else
        {
            object->set(7, true);
        }
    }
}

namespace Renderer
{
// FUNCTION: 0x004675D0
void EclipseUmbraScene::RemoveNode(Graphics::IRenderableNode *node)
{
    GraphicsStructures::ObjectNodeEmitter *emitter;
    int kind = node->GetKind();
    switch (kind)
    {
    case 6:
    case 7:
        emitter = reinterpret_cast<GraphicsStructures::ObjectNodeEmitter *>(reinterpret_cast<char *>(node) - 0x180);
        emitters.RemoveValue(emitter);
        break;
    }
    UmbraBinding *binding = static_cast<UmbraBinding *>(node->umbraBlock);
    if (binding != 0)
    {
        Umbra::ReferenceCount *ref = reinterpret_cast<Umbra::ReferenceCount *>(binding->object);
        if (ref != 0)
        {
            ::operator delete(ref->getUserPointer());
            ref->setUserPointer(0);
            ref->release();
        }
        ReleaseUmbraBinding(static_cast<UmbraBinding *>(node->umbraBlock));
        Umbra::ReferenceCount *ref8 = static_cast<UmbraBinding *>(node->umbraBlock)->ref8;
        if (ref8 != 0)
        {
            ref8->release();
        }
        ::operator delete(node->umbraBlock);
        node->umbraBlock = 0;
    }
}

// FUNCTION: 0x00467670
void EclipseUmbraScene::RemoveObject(Graphics::IBaseObject *objectInterface)
{
    GraphicsStructures::Object *object = static_cast<GraphicsStructures::Object *>(objectInterface);
    char *objectData = reinterpret_cast<char *>(object);
    Graphics::IBaseObject *base = reinterpret_cast<Graphics::IBaseObject *>(objectData + 8);
    unsigned int flags = base->GetFlags();
    if ((flags & 0x100) != 0 && object->umbraProxy != 0)
    {
        UmbraBinding *binding = static_cast<UmbraBinding *>(object->umbraProxy);
        Umbra::ReferenceCount *ref = reinterpret_cast<Umbra::ReferenceCount *>(binding->object);
        if (ref != 0)
        {
            ::operator delete(ref->getUserPointer());
            ref->setUserPointer(0);
            ref->release();
        }
        ReleaseUmbraBinding(static_cast<UmbraBinding *>(object->umbraProxy));
        ::operator delete(object->umbraProxy);
        object->umbraProxy = 0;
        return;
    }
    Graphics::IRenderable *renderable = reinterpret_cast<Graphics::IRenderable *>(objectData + 4);
    RenderableNodes *nodes = renderable->GetRenderableNodes();
    unsigned int index = 0;
    if (nodes->size() > 0)
    {
        do
        {
            Graphics::IRenderableNode **entry =
                index < nodes->InlineSize() ? &nodes->CheckedAt(index) : &RenderableNodes::s_default;
            RemoveNode(*entry);
            ++index;
        } while (index < nodes->size());
    }
}

// FUNCTION: 0x00467750
EclipseUmbraScene::EclipseUmbraScene(Graphics::ISceneInstance *owner)
    : scene(owner), viewPosition(0.0f, 0.0f, 0.0f), cutoff(1.0f), cutoffEnabled(1), renderingSuspended(0), unk50(0),
      emitters(0), unk70(0)
{
    umbraCommander = new EclipseUmbraCommander(this);
    cameraCell = Umbra::Cell::create();
    shadowCell = Umbra::Cell::create();
    unk20 = Umbra::Cell::create();
    camera = Umbra::Camera::create();
    camera->setBitMask(1);
    camera->setCell(cameraCell);
    Vector3 center;
    center.z = 0.0f;
    center.y = 0.0f;
    center.x = 0.0f;
    D3DMATRIX matrix = *static_cast<const D3DMATRIX *>(Math::Matrix4x4f::GetIdentity());
    const Umbra::Matrix4x4 &transform = reinterpret_cast<const Umbra::Matrix4x4 &>(matrix);
    camera->setCameraToCellMatrix(transform);
    cameraCell->setCellToWorldMatrix(transform);
    unitSphereModel = Umbra::SphereModel::create(reinterpret_cast<const Umbra::Vector3 &>(center), 1.0f);
    gui3dMask = 0;
    unsigned __int64 mask = Graphics::ParseMaterialCategory(L"3dgui");
    gui3dMask |= mask;
    s_nonOpaquePassMask = 0;
    s_nonOpaquePassMask |= Graphics::ParseMaterialCategory(L"3dgui");
    s_nonOpaquePassMask |= Graphics::ParseMaterialCategory(L"transparent");
    s_nonOpaquePassMask |= Graphics::ParseMaterialCategory(L"PunchThrough");
}

static __forceinline void BindObject(Umbra::Object *proxy, Graphics::IBaseObject *object)
{
    UserPointer *user = new UserPointer;
    if (user)
    {
        user->node = 0;
        user->object = object;
    }
    else
    {
        user = 0;
    }
    reinterpret_cast<Umbra::ReferenceCount *>(proxy)->setUserPointer(user);
}

static __forceinline GraphicsStructures::Object *GetNodeOwner(Graphics::IRenderableNode *node)
{
    return static_cast<GraphicsStructures::Object *>(node->GetOwnerRenderable());
}

static __forceinline float GetRadius(const Math::Sphere *sphere)
{
    return sphere->radius;
}

static __forceinline void BindNode(Umbra::Object *proxy, Graphics::IRenderableNode *node)
{
    UserPointer *user = new UserPointer;
    if (user)
    {
        user->node = node;
        user->object = 0;
    }
    else
    {
        user = 0;
    }
    reinterpret_cast<Umbra::ReferenceCount *>(proxy)->setUserPointer(user);
}

// FUNCTION: 0x004678F0
void EclipseUmbraScene::AddNode(Graphics::IRenderableNode *node)
{
    Umbra::Object *secondary = 0;
    Umbra::OBBModel *model = 0;
    bool enabled = false;
    Umbra::Object *object;
    switch (node->GetKind())
    {
    case 1: {
        bool nonOpaque =
            node->GetMaterialInstance() &&
            (static_cast<Graphics::MaterialObjectInstance *>(node->GetMaterialInstance())->GetCategories() &
             s_nonOpaquePassMask) != 0;
        bool excluded = node->GetMaterialInstance() &&
                        (static_cast<Graphics::MaterialObjectInstance *>(node->GetMaterialInstance())->GetCategories() &
                         gui3dMask) != 0;
        enabled = !(node->flags & 0x40) && !nonOpaque;
        GraphicsStructures::ObjectNodeMesh *mesh = static_cast<GraphicsStructures::ObjectNodeMesh *>(node);
        if (!excluded && mesh->GetMeshChunkFlag_0x1D0())
        {
            Math::Sphere sphere;
            Math::AABB bounds;
            mesh->GetBounds(&sphere, &bounds);
            model = CreateObbModel(bounds);
            object = Umbra::Object::create(reinterpret_cast<Umbra::Model *>(model));
            Math::Matrix4x4f world;
            world = *reinterpret_cast<const Math::Matrix4x4f *>(mesh->GetWorldMatrix());
            Math::Matrix4x4f transposed;
            Math::Matrix4x4f transform = *world.Transpose(&transposed);
            object->setObjectToCellMatrix(transform.m);
            if (mesh->slot08() && !mesh->IsWorldPlacementBaked() && (GetNodeOwner(node)->GetFlags() & 0x10000))
            {
                secondary = Umbra::Object::create(reinterpret_cast<Umbra::Model *>(model));
                secondary->setObjectToCellMatrix(transform.m);
            }
        }
        else
        {
            object = Umbra::Object::create(reinterpret_cast<Umbra::Model *>(unitSphereModel));
            object->set(7, true);
        }
        break;
    }
    case 8:
        object = Umbra::Object::create(reinterpret_cast<Umbra::Model *>(unitSphereModel));
        object->set(7, true);
        enabled = true;
        break;
    case 10:
        object = Umbra::Object::create(reinterpret_cast<Umbra::Model *>(unitSphereModel));
        object->set(7, true);
        enabled = true;
        break;
    case 0x13:
    case 0x14:
        enabled = false;
        object = Umbra::Object::create(reinterpret_cast<Umbra::Model *>(unitSphereModel));
        object->set(7, true);
        break;
    case 6:
    case 7: {
        emitters.push_back(static_cast<GraphicsStructures::ObjectNodeEmitter *>(node));
        Vector3f center(0.0f, 0.0f, 0.0f);
        Vector3 halfExtents(1.0f, 1.0f, 1.0f);
        model = Umbra::OBBModel::create(reinterpret_cast<const Umbra::Vector3 &>(center),
                                        reinterpret_cast<const Umbra::Vector3 &>(halfExtents));
        object = Umbra::Object::create(reinterpret_cast<Umbra::Model *>(model));
        Math::Matrix4x4f world;
        world = *reinterpret_cast<const Math::Matrix4x4f *>(node->GetWorldMatrix());
        Math::Matrix4x4f transposed;
        Math::Matrix4x4f transform = *world.Transpose(&transposed);
        object->setObjectToCellMatrix(transform.m);
        object->set(7, true);
        enabled = false;
        break;
    }
    case 0xC:
        object = Umbra::Object::create(reinterpret_cast<Umbra::Model *>(unitSphereModel));
        object->set(7, true);
        break;
    case 0xB: {
        GraphicsStructures::SpeedTreeForest *forest = static_cast<GraphicsStructures::SpeedTreeForest *>(node);
        if (forest->HasNoInstances())
        {
            return;
        }
        Math::AABB bounds;
        bounds = &forest->cameraBounds;
        model = CreateObbModel(bounds);
        object = Umbra::Object::create(reinterpret_cast<Umbra::Model *>(model));
        enabled = true;
        break;
    }
    case 0x15: {
        object = Umbra::Object::create(reinterpret_cast<Umbra::Model *>(unitSphereModel));
        Math::Matrix4x4f identity = *static_cast<const Math::Matrix4x4f *>(Math::Matrix4x4f::GetIdentity());
        object->setObjectToCellMatrix(identity.m);
        object->set(7, true);
        enabled = false;
        break;
    }
    default: {
        object = Umbra::Object::create(reinterpret_cast<Umbra::Model *>(unitSphereModel));
        if (node->GetOwnerRenderable() && (GetNodeOwner(node)->GetFlags() & 0x40) && node->GetBoundingSphere())
        {
            Math::Sphere *sphere = static_cast<Math::Sphere *>(node->GetBoundingSphere());
            Vector3f scale(GetRadius(sphere), GetRadius(sphere), GetRadius(sphere));
            Math::Matrix4x4f scaled;
            Math::Matrix4x4f::FromScale(scaled.m, &scale.x);
            Math::Matrix4x4f transform;
            transform = scaled;
            transform.row3.x = sphere->center.x;
            transform.row3.y = sphere->center.y;
            transform.row3.z = sphere->center.z;
            Math::Matrix4x4f copy = transform;
            object->setObjectToCellMatrix(copy.m);
            enabled = true;
        }
        else
        {
            Math::Matrix4x4f identity = *static_cast<const Math::Matrix4x4f *>(Math::Matrix4x4f::GetIdentity());
            object->setObjectToCellMatrix(identity.m);
            object->set(7, true);
        }
        break;
    }
    }

    if (node->GetOwnerRenderable() &&
        ((GetNodeOwner(node)->GetFlags() & 0x1000) || (GetNodeOwner(node)->GetFlags() & 0x200)))
    {
        object->set(7, true);
        enabled = false;
    }
    BindNode(object, node);
    object->setCell(cameraCell);
    object->set(8, enabled);
    if (secondary)
    {
        BindNode(secondary, node);
        secondary->setCell(shadowCell);
        secondary->set(8, false);
    }
    if (node->flags & 0x600)
    {
        object->set(0, false);
        if (secondary)
        {
            secondary->set(0, false);
        }
    }
    if (node->flags & 0x10)
    {
        object->set(8, false);
    }
    if (node->umbraBlock)
    {
        RemoveNode(node);
    }
    UmbraBinding *binding = new UmbraBinding();
    binding->ref4 = reinterpret_cast<Umbra::ReferenceCount *>(secondary);
    binding->object = object;
    binding->ref8 = reinterpret_cast<Umbra::ReferenceCount *>(model);
    binding->enabled = enabled;
    node->umbraBlock = binding;
}

// FUNCTION: 0x00467FF0
void EclipseUmbraScene::AddObject(Graphics::IBaseObject *objectInterface)
{
    struct
    {
        EclipseUmbraScene *volatile scene;
        Graphics::IRenderableNode **end;
    } state;
    // Both branches reuse the incoming object's slot for the start of the node range.
    Graphics::IRenderableNode **&begin = reinterpret_cast<Graphics::IRenderableNode **&>(objectInterface);
    state.scene = this;
    if (!objectInterface)
    {
        return;
    }
    GraphicsStructures::Object *object = static_cast<GraphicsStructures::Object *>(objectInterface);

    if (object->GetFlags() & 0x100)
    {
        Umbra::Object *first = Umbra::Object::create(reinterpret_cast<Umbra::Model *>(unitSphereModel));
        Umbra::Object *second = Umbra::Object::create(reinterpret_cast<Umbra::Model *>(unitSphereModel));
        first->setCell(cameraCell);
        second->setCell(shadowCell);
        BindObject(first, objectInterface);
        BindObject(second, objectInterface);
        UmbraBinding *binding = new UmbraBinding();
        binding->object = first;
        binding->ref4 = reinterpret_cast<Umbra::ReferenceCount *>(second);
        binding->ref8 = 0;
        first->set(8, true);
        second->set(8, false);
        binding->enabled = true;
        object->umbraProxy = binding;
        object->SyncUmbraProxyVisibility();

        object->GetRenderableNodes()->GetRange(&begin, &state.end);
        Graphics::IRenderableNode **it = static_cast<Graphics::IRenderableNode **volatile &>(begin);
        Graphics::IRenderableNode **last = static_cast<Graphics::IRenderableNode **volatile &>(state.end);
        for (; it < last; ++it)
        {
            Graphics::IRenderableNode *node = *it;
            if (node->GetKind() == 0x15)
            {
                state.scene->AddNode(node);
            }
            Graphics::MaterialObjectInstance *material =
                static_cast<Graphics::MaterialObjectInstance *>(node->GetMaterialInstance());
            if (!(material->GetCategories() & s_nonOpaquePassMask))
            {
                SetRenderableFlags(node, node->flags | 8);
            }
        }
    }
    else
    {
        RenderableNodes *nodes = object->GetRenderableNodes();
        if (nodes->empty())
        {
            object->SetFlagBits(0x20);
            return;
        }
        for (unsigned i = 0; i < nodes->size(); ++i)
        {
            state.scene->AddNode((*nodes)[i]);
        }
        nodes->GetRange(&begin, &state.end);
        Graphics::IRenderableNode **it = static_cast<Graphics::IRenderableNode **volatile &>(begin);
        Graphics::IRenderableNode **last = static_cast<Graphics::IRenderableNode **volatile &>(state.end);
        for (; it < last; ++it)
        {
            if (state.scene->ApplyCutoffToNode(*it))
            {
                Graphics::IRenderableNode *node = *it;
                SetRenderableFlags(node, node->flags | 0x100);
            }
        }
    }
}
} // namespace Renderer
