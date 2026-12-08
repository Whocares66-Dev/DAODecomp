// The original translation unit of the object 0x004662A0..0x00468250 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Renderer/EclipseUmbraScene.h"
#include "Renderer/EclipseUmbraCommander.h"
#include "Renderer/ICameraInternal.h"
#include "Renderer/IPartitionUmbraCommander.h"
#include "Renderer/OrthogonalCamera.h"
#include "Renderer/ShadowMaps.h"
#include "Umbra/Camera.h"
#include "Umbra/Cell.h"
#include "Umbra/Matrix4x4.h"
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
#include "dao_vc8_intrin.h"
#include "Graphics/ISceneInstance.h"
#pragma intrinsic(_ReadWriteBarrier)

typedef ECBase::ECList<GraphicsStructures::Object *> SceneObjectList;

typedef ECBase::ECDynArray<Graphics::IRenderableNode *> RenderableNodes;

// These template members are called out of line in the executable.
template __declspec(noinline) std::pair<std::list<GraphicsStructures::Object *>::iterator, bool>::pair();

template __declspec(noinline) bool std::vector<Graphics::IRenderableNode *>::empty() const;

extern Eclipse::IGraphicsInternal *g_graphics;

unsigned char g_rendererSceneEnabled = 1;

float g_cutoffFade = 1.0f;

inline Math::CollisionObject &Math::CollisionObject::operator=(const CollisionObject &source)
{
    const CollisionObject *src = &source;
    matrices[0].row[0] = src->matrices[0].row[0];
    matrices[0].row[1] = src->matrices[0].row[1];
    matrices[0].row[2] = src->matrices[0].row[2];
    matrices[0].row[3] = src->matrices[0].row[3];
    matrices[1].row[0] = src->matrices[1].row[0];
    matrices[1].row[1] = src->matrices[1].row[1];
    matrices[1].row[2] = src->matrices[1].row[2];
    matrices[1].row[3] = src->matrices[1].row[3];
    matrices[2].row[0] = src->matrices[2].row[0];
    matrices[2].row[1] = src->matrices[2].row[1];
    matrices[2].row[2] = src->matrices[2].row[2];
    matrices[2].row[3] = src->matrices[2].row[3];
    matrices[3].row[0] = src->matrices[3].row[0];
    matrices[3].row[1] = src->matrices[3].row[1];
    matrices[3].row[2] = src->matrices[3].row[2];
    matrices[3].row[3] = src->matrices[3].row[3];
    return *this;
}

inline Math::AABB &Math::AABB::operator=(const AABB &source)
{
    const Math::AABB *s = &source;
    CollisionObject::operator=(source);
    min.v = s->min.v;
    max.v = s->max.v;
    center.v = s->center.v;
    return *this;
}

namespace SpeedTree
{
void SetCameraAndLodFactor(Graphics::ICamera *camera);

} // namespace SpeedTree

namespace Renderer
{
template <class T> static inline Umbra::ReferenceCount *AsUmbraRef(T *p)
{
    return reinterpret_cast<Umbra::ReferenceCount *>(p);
}

template <class T> static inline const Umbra::Vector3 &AsUmbraVec3(const T &v)
{
    return reinterpret_cast<const Umbra::Vector3 &>(v);
}

unsigned __int64 EclipseUmbraScene::s_nonOpaquePassMask;

static inline SceneObjectList *GetSceneObjects(Graphics::ISceneInstance *scene)
{
    return static_cast<SceneObjectList *>(scene->GetObjects());
}

static inline void SetRenderableFlags(Graphics::IRenderableNode *node, unsigned int flags);

// The local class's destructor, out of line: a jump into the imported Umbra::Commander::~Commander.
// FUNCTION: 0x004662A0 NullCommander::~NullCommander

} // namespace Renderer

// FUNCTION: 0x004662D0
void Math::Matrix4x4f::Inverse(float *out, float *in)
{

    float fVar2;

    float fVar4;

    float fVar6;

    float fVar8;

    float fVar10;

    float fVar12;

    float fVar14;

    float fVar16;

    float fVar18;

    float fVar20;

    float fVar22;

    float fVar24;

    float fVar26;

    float fVar28;

    float fVar30;

    float fVar1_0 = in[12];

    float fVar2_0 = in[13];

    float fVar3_0 = in[14];

    float fVar4_0 = in[15];

    float fVar5_0 = *in;

    float fVar6_0 = in[1];

    float fVar7_0 = in[2];

    float fVar8_0 = in[3];

    float fVar9_0 = in[4];

    float fVar10_0 = in[5];

    float fVar11_0 = in[6];

    float fVar12_0 = in[7];

    float fVar13_0 = in[8];

    float fVar14_0 = in[9];

    float fVar15_0 = in[10];

    float fVar16_0 = in[11];

    float fVar22_0 = fVar2_0 * fVar13_0 - fVar1_0 * fVar14_0;

    float fVar18_0 = fVar3_0 * fVar13_0 - fVar15_0 * fVar1_0;

    float fVar17_0 = fVar4_0 * fVar13_0 - fVar16_0 * fVar1_0;

    float fVar21_0 = fVar14_0 * fVar3_0 - fVar15_0 * fVar2_0;

    float fVar20_0 = fVar4_0 * fVar14_0 - fVar16_0 * fVar2_0;

    float fVar19_0 = fVar15_0 * fVar4_0 - fVar3_0 * fVar16_0;

    *out = (fVar10_0 * fVar19_0 - fVar11_0 * fVar20_0) + fVar12_0 * fVar21_0;

    out[4] = -(fVar18_0 * fVar12_0 + (fVar19_0 * fVar9_0 - fVar17_0 * fVar11_0));

    out[8] = (fVar20_0 * fVar9_0 - fVar17_0 * fVar10_0) + fVar22_0 * fVar12_0;

    out[12] = -((fVar21_0 * fVar9_0 - fVar18_0 * fVar10_0) + fVar22_0 * fVar11_0);

    float fVar24_0 = -((fVar6_0 * fVar19_0 - fVar7_0 * fVar20_0) + fVar8_0 * fVar21_0);

    out[1] = fVar24_0;

    float fVar29_0 = fVar18_0 * fVar8_0 + (fVar5_0 * fVar19_0 - fVar17_0 * fVar7_0);

    out[5] = fVar29_0;

    float fVar28_0 = -(fVar22_0 * fVar8_0 + (fVar20_0 * fVar5_0 - fVar17_0 * fVar6_0));

    out[9] = fVar28_0;

    float fVar21_1 = fVar22_0 * fVar7_0 + (fVar21_0 * fVar5_0 - fVar18_0 * fVar6_0);

    out[13] = fVar21_1;

    float fVar19_1 = fVar9_0 * fVar4_0 - fVar12_0 * fVar1_0;

    float fVar18_1 = fVar9_0 * fVar2_0 - fVar10_0 * fVar1_0;

    float fVar30_0 = fVar9_0 * fVar3_0 - fVar11_0 * fVar1_0;

    float fVar17_1 = fVar10_0 * fVar3_0 - fVar11_0 * fVar2_0;

    float fVar1_1 = fVar10_0 * fVar4_0 - fVar12_0 * fVar2_0;

    float fVar2_1 = fVar11_0 * fVar4_0 - fVar12_0 * fVar3_0;

    float fVar22_1 = fVar17_1 * fVar8_0 + (fVar2_1 * fVar6_0 - fVar1_1 * fVar7_0);

    out[2] = fVar22_1;

    float fVar20_1 = -(fVar30_0 * fVar8_0 + (fVar2_1 * fVar5_0 - fVar19_1 * fVar7_0));

    out[6] = fVar20_1;

    float fVar19_2 = fVar18_1 * fVar8_0 + (fVar1_1 * fVar5_0 - fVar19_1 * fVar6_0);

    out[10] = fVar19_2;

    float fVar17_2 = -(fVar18_1 * fVar7_0 + (fVar17_1 * fVar5_0 - fVar30_0 * fVar6_0));

    out[14] = fVar17_2;

    float fVar4_1 = fVar14_0 * fVar9_0 - fVar13_0 * fVar10_0;

    float fVar18_2 = fVar15_0 * fVar9_0 - fVar13_0 * fVar11_0;

    float fVar13_1 = fVar16_0 * fVar9_0 - fVar13_0 * fVar12_0;

    float fVar3_1 = fVar15_0 * fVar10_0 - fVar14_0 * fVar11_0;

    float fVar1_2 = fVar16_0 * fVar10_0 - fVar14_0 * fVar12_0;

    float fVar2_2 = fVar11_0 * fVar16_0 - fVar15_0 * fVar12_0;

    float fVar10_1 = -(fVar3_1 * fVar8_0 + (fVar2_2 * fVar6_0 - fVar1_2 * fVar7_0));

    out[3] = fVar10_1;

    float fVar9_1 = fVar18_2 * fVar8_0 + (fVar2_2 * fVar5_0 - fVar13_1 * fVar7_0);

    out[7] = fVar9_1;

    float fVar2_3 = -(fVar4_1 * fVar8_0 + (fVar1_2 * fVar5_0 - fVar6_0 * fVar13_1));

    out[11] = fVar2_3;

    float fVar3_2 = (fVar3_1 * fVar5_0 - fVar18_2 * fVar6_0) + fVar7_0 * fVar4_1;

    out[15] = fVar3_2;

    float fVar1_3 = (out[4]) * fVar6_0 + (*out) * fVar5_0 + (out[8]) * fVar7_0 + (out[12]) * fVar8_0;

    if (!(fVar1_3 == 1.0f))
    {

        fVar1_3 = 1.0 / fVar1_3;

        *out = fVar1_3 * (*out);

        out[1] = fVar1_3 * fVar24_0;

        out[2] = fVar1_3 * fVar22_1;

        out[3] = fVar1_3 * fVar10_1;

        out[4] = fVar1_3 * (out[4]);

        out[5] = fVar1_3 * fVar29_0;

        out[6] = fVar1_3 * fVar20_1;

        out[7] = fVar1_3 * fVar9_1;

        out[8] = (out[8]) * fVar1_3;

        out[9] = fVar1_3 * fVar28_0;

        out[10] = fVar1_3 * fVar19_2;

        out[11] *= fVar1_3;

        out[12] = fVar1_3 * (out[12]);

        out[13] = fVar1_3 * fVar21_1;

        out[14] = fVar1_3 * fVar17_2;

        out[15] = fVar3_2 * fVar1_3;

        return;
    }
}

namespace Renderer
{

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

// FUNCTION: 0x00466930
bool EclipseUmbraScene::ApplyCutoffToMesh(GraphicsStructures::ObjectNodeMesh *meshNode)
{
    __assume(meshNode != 0);
    Graphics::IRenderableNode *node = meshNode;
    Graphics::MaterialObjectInstance *material =
        node->GetMaterialInstance();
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

static inline void SetSceneRow(Math::Matrix4x4f &matrix, unsigned row, float x, float y, float z, float w)
{
    Math::Vector4f values(x, y, z, w);
    matrix.SetRow(row, &values.x);
}

static inline float ProjectionSpan(const Math::Matrix4x4f &projection, float nearPlane,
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
        // The x86 inverse entry receives the scene in ECX and only uses its two matrix buffers.
        typedef void (EclipseUmbraScene::*InvertMatrices)(float *, float *);
        const InvertMatrices invert = reinterpret_cast<InvertMatrices>(&Math::Matrix4x4f::Inverse);
        (this->*invert)(inverse.m, copy.m);
        camera->setCameraToCellMatrix(reinterpret_cast<const Umbra::Matrix4x4 &>(inverse));
    }
    float nearPlane = cam->GetNear() < 9.999999747378752e-05 ? 0.0001f : cam->GetNear();
    float farPlane = 10.0 > cam->GetFar() ? 10.0f : cam->GetFar();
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
    return Umbra::OBBModel::create(AsUmbraVec3(lowerBound), AsUmbraVec3(upperBound));
}

} // namespace Renderer

// FUNCTION: 0x00466F10
template <> Graphics::IRenderableNode **ECBase::ECDynArray<Graphics::IRenderableNode *>::GetAt(unsigned int index)
{
    if (index < size())
        return &std::vector<Graphics::IRenderableNode *>::operator[](index);
    return &s_default;
}

namespace Renderer
{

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
            ObjectNodeMesh *mesh = &static_cast<ObjectNodeMesh &>(*node);
            if (mesh->GetByte1C9())
            {
                return ApplyCutoffToMesh(mesh);
            }
        }
        else if (kind == 6 || kind == 7 || kind == 0x13 || kind == 0x14)
        {
            ObjectNodeEmitter *emitter = &static_cast<ObjectNodeEmitter &>(*node);
            Object *owner = emitter->owner;
            __assume(owner != 0);
            if (static_cast<Graphics::IBaseObject *>(owner)->GetFlags() & 8)
            {
                emitter->opacity = cutoff;
            }
        }
        else if (kind == 0x16)
        {
            ObjectNodeEmitterGroup *group = &static_cast<ObjectNodeEmitterGroup &>(*node);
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

static inline void SetRenderableFlags(Graphics::IRenderableNode *node, unsigned int flags)
{
    unsigned int oldFlags = node->flags;
    node->flags = flags;
    if (flags != oldFlags)
    {
        node->SyncUmbraProperties(oldFlags);
    }
}

static inline void ClearList(EclipseUmbraScene *scene, SceneObjectList *list, SceneObjectList::Cursor *cursor,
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
        SpeedTree::SetCameraAndLodFactor(static_cast<Graphics::ICamera *>(view));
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
    unitSphereModel->release();
    unitSphereModel = 0;
    AsUmbraRef(camera)->release();
    camera = 0;
    AsUmbraRef(cameraCell)->release();
    cameraCell = 0;
    AsUmbraRef(shadowCell)->release();
    shadowCell = 0;
    AsUmbraRef(unk20)->release();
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
        emitter = &static_cast<GraphicsStructures::ObjectNodeEmitter &>(*node);
        emitters.RemoveValue(emitter);
        break;
    }
    UmbraBinding *binding = static_cast<UmbraBinding *>(node->umbraBlock);
    if (binding != 0)
    {
        Umbra::ReferenceCount *ref = AsUmbraRef(binding->object);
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
    unsigned int flags = object->GetFlags();
    if ((flags & 0x100) != 0 && object->umbraProxy != 0)
    {
        UmbraBinding *binding = static_cast<UmbraBinding *>(object->umbraProxy);
        Umbra::ReferenceCount *ref = AsUmbraRef(binding->object);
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
    RenderableNodes *nodes = object->GetRenderableNodes();
    for (unsigned int index = 0; index < nodes->size(); ++index)
    {
        Graphics::IRenderableNode **entry =
            index < nodes->InlineSize() ? &nodes->CheckedAt(index) : &RenderableNodes::s_default;
        RemoveNode(*entry);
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
    Umbra::Matrix4x4 transform = *reinterpret_cast<const Umbra::Matrix4x4 *>(Math::Matrix4x4f::GetIdentity());
    camera->setCameraToCellMatrix(transform);
    cameraCell->setCellToWorldMatrix(transform);
    unitSphereModel = Umbra::SphereModel::create(AsUmbraVec3(center), 1.0f);
    gui3dMask = 0;
    unsigned __int64 mask = Graphics::ParseMaterialCategory(L"3dgui");
    gui3dMask |= mask;
    s_nonOpaquePassMask = 0;
    s_nonOpaquePassMask |= Graphics::ParseMaterialCategory(L"3dgui");
    s_nonOpaquePassMask |= Graphics::ParseMaterialCategory(L"transparent");
    s_nonOpaquePassMask |= Graphics::ParseMaterialCategory(L"PunchThrough");
}

static inline void BindObject(Umbra::Object *proxy, Graphics::IBaseObject *object)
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
    AsUmbraRef(proxy)->setUserPointer(user);
}

static __forceinline GraphicsStructures::Object *GetNodeOwner(Graphics::IRenderableNode *node)
{
    return static_cast<GraphicsStructures::Object *>(node->GetOwnerRenderable());
}

static inline float GetRadius(const Math::Sphere *sphere)
{
    return sphere->radius;
}

static inline void BindNode(Umbra::Object *proxy, Graphics::IRenderableNode *node)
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
    AsUmbraRef(proxy)->setUserPointer(user);
}

// NONMATCHING: 6 bytes differ; declaration-count tie listed in dev/decl-count-flaky.txt (independent loads esi=[ebp+8] and edi=[esp+0x2c] swap at +0x51e after Umbra::Object::set)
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
            (node->GetMaterialInstance()->GetCategories() &
             s_nonOpaquePassMask) != 0;
        bool excluded = node->GetMaterialInstance() &&
                        (node->GetMaterialInstance()->GetCategories() &
                         gui3dMask) != 0;
        enabled = !(node->flags & 0x40) && !nonOpaque;
        GraphicsStructures::ObjectNodeMesh *mesh = static_cast<GraphicsStructures::ObjectNodeMesh *>(node);
        if (!excluded && mesh->GetMeshChunkFlag_0x1D0())
        {
            Math::Sphere sphere;
            Math::AABB bounds;
            mesh->GetBounds(&sphere, &bounds);
            model = CreateObbModel(bounds);
            object = Umbra::Object::create(model);
            Math::Matrix4x4f world;
            world = *static_cast<const Math::Matrix4x4f *>(static_cast<const void *>(mesh->GetWorldMatrix()));
            Math::Matrix4x4f transposed;
            Math::Matrix4x4f transform = *world.Transpose(&transposed);
            object->setObjectToCellMatrix(transform.m);
            if (mesh->slot08() && !mesh->IsWorldPlacementBaked() && (GetNodeOwner(node)->GetFlags() & 0x10000))
            {
                secondary = Umbra::Object::create(model);
                secondary->setObjectToCellMatrix(transform.m);
            }
        }
        else
        {
            object = Umbra::Object::create(unitSphereModel);
            object->set(7, true);
        }
        break;
    }
    case 8:
        object = Umbra::Object::create(unitSphereModel);
        object->set(7, true);
        enabled = true;
        break;
    case 10:
        object = Umbra::Object::create(unitSphereModel);
        object->set(7, true);
        enabled = true;
        break;
    case 0x13:
    case 0x14:
        enabled = false;
        object = Umbra::Object::create(unitSphereModel);
        object->set(7, true);
        break;
    case 6:
    case 7: {
        emitters.push_back(static_cast<GraphicsStructures::ObjectNodeEmitter *>(node));
        Vector3f center(0.0f, 0.0f, 0.0f);
        Vector3 halfExtents(1.0f, 1.0f, 1.0f);
        model = Umbra::OBBModel::create(AsUmbraVec3(center), AsUmbraVec3(halfExtents));
        object = Umbra::Object::create(model);
        Math::Matrix4x4f world;
        world = *static_cast<const Math::Matrix4x4f *>(static_cast<const void *>(node->GetWorldMatrix()));
        Math::Matrix4x4f transposed;
        Math::Matrix4x4f transform = *world.Transpose(&transposed);
        object->setObjectToCellMatrix(transform.m);
        object->set(7, true);
        enabled = false;
        break;
    }
    case 0xC:
        object = Umbra::Object::create(unitSphereModel);
        object->set(7, true);
        break;
    case 0xB: {
        GraphicsStructures::SpeedTreeForest *forest = static_cast<GraphicsStructures::SpeedTreeForest *>(node);
        if (forest->HasNoInstances())
        {
            return;
        }
        Math::AABB bounds;
        bounds = forest->cameraBounds;
        model = CreateObbModel(bounds);
        object = Umbra::Object::create(model);
        enabled = true;
        break;
    }
    case 0x15: {
        object = Umbra::Object::create(unitSphereModel);
        Math::Matrix4x4f identity = *Math::Matrix4x4f::GetIdentity();
        object->setObjectToCellMatrix(identity.m);
        object->set(7, true);
        enabled = false;
        break;
    }
    default: {
        object = Umbra::Object::create(unitSphereModel);
        if (node->GetOwnerRenderable() && (GetNodeOwner(node)->GetFlags() & 0x40) && node->GetBoundingSphere())
        {
            Math::Sphere *sphere = node->GetBoundingSphere();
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
            Math::Matrix4x4f identity = *Math::Matrix4x4f::GetIdentity();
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
    binding->ref4 = AsUmbraRef(secondary);
    binding->object = object;
    binding->ref8 = model;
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
        Umbra::Object *first = Umbra::Object::create(unitSphereModel);
        Umbra::Object *second = Umbra::Object::create(unitSphereModel);
        first->setCell(cameraCell);
        second->setCell(shadowCell);
        BindObject(first, objectInterface);
        BindObject(second, objectInterface);
        UmbraBinding *binding = new UmbraBinding();
        binding->object = first;
        binding->ref4 = AsUmbraRef(second);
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
                node->GetMaterialInstance();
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
