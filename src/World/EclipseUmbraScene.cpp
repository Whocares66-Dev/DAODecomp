#include "PCH/GraphicsPCH.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Renderer/EclipseUmbraScene.h"
#include "Renderer/EclipseUmbraCommander.h"
#include "Renderer/IPartitionUmbraCommander.h"
#include "Renderer/OrthogonalCamera.h"
#include "Renderer/ShadowMaps.h"
#include "Umbra/Camera.h"
#include "Umbra/Cell.h"
#include "Umbra/Matrix4x4.h"
#include "Umbra/OBBModel.h"
#include "Umbra/ReferenceCount.h"
#include "Umbra/SphereModel.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/MaterialObjectInstance.h"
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
#include "Graphics.h"
#include "SpeedTree.h"

typedef ECBase::ECList<GraphicsStructures::Object *> SceneObjectList;

typedef ECBase::ECDynArray<Graphics::IRenderableNode *> RenderableNodes;

// These template members are called out of line in the executable.
template __declspec(noinline) std::pair<std::list<GraphicsStructures::Object *>::iterator, bool>::pair();

template __declspec(noinline) bool std::vector<Graphics::IRenderableNode *>::empty() const;

extern Eclipse::IGraphicsInternal *g_graphics;

unsigned char g_rendererSceneEnabled = 1;

extern float g_cutoffFade;
extern float g_emitterLodDistance0[3];

// UpdateEmitters calls the executable's import thunk at 0x0041E870.
extern "C" unsigned long __stdcall GetTickCount();

inline Math::CollisionObject &Math::CollisionObject::operator=(const CollisionObject &source)
{
    matrices[0] = source.matrices[0];
    matrices[1] = source.matrices[1];
    matrices[2] = source.matrices[2];
    matrices[3] = source.matrices[3];
    return *this;
}

inline Math::AABB &Math::AABB::operator=(const AABB &source)
{
    CollisionObject::operator=(source);
    min.v = source.min.v;
    max.v = source.max.v;
    center.v = source.center.v;
    return *this;
}

namespace Renderer
{
template <class T> static inline const Umbra::Vector3 &AsUmbraVec3(const T &v)
{
    return reinterpret_cast<const Umbra::Vector3 &>(v);
}

unsigned __int64 EclipseUmbraScene::s_nonOpaquePassMask;

// The local class's destructor, out of line: a jump into the imported Umbra::Commander::~Commander.
// FUNCTION: 0x004662A0 NullCommander::~NullCommander

} // namespace Renderer

// FUNCTION: 0x004662D0
void Renderer::EclipseUmbraScene::Inverse(Umbra::Matrix4x4 &out, const Math::Matrix4x4f &in)
{
    const float m30 = in.m[12];
    const float m31 = in.m[13];
    const float m32 = in.m[14];
    const float m33 = in.m[15];

    const float m00 = in.m[0];
    const float m01 = in.m[1];
    const float m02 = in.m[2];
    const float m03 = in.m[3];
    const float m10 = in.m[4];
    const float m11 = in.m[5];
    const float m12 = in.m[6];
    const float m13 = in.m[7];
    const float m20 = in.m[8];
    const float m21 = in.m[9];
    const float m22 = in.m[10];
    const float m23 = in.m[11];

    // The four digits of each minor are its two row indices followed by its two column indices.
    const float minor2301 = m31 * m20 - m30 * m21;
    const float minor2302 = m32 * m20 - m22 * m30;
    const float minor2303 = m33 * m20 - m23 * m30;
    const float minor2312 = m21 * m32 - m22 * m31;
    const float minor2313 = m33 * m21 - m23 * m31;
    const float minor2323 = m22 * m33 - m32 * m23;

    out.row0.x = (m11 * minor2323 - m12 * minor2313) + m13 * minor2312;
    out.row1.x = -(minor2302 * m13 + (minor2323 * m10 - minor2303 * m12));
    out.row2.x = (minor2313 * m10 - minor2303 * m11) + minor2301 * m13;
    out.row3.x = -((minor2312 * m10 - minor2302 * m11) + minor2301 * m12);

    const float cofactor10 = -((m01 * minor2323 - m02 * minor2313) + m03 * minor2312);
    out.row0.y = cofactor10;
    const float cofactor11 = minor2302 * m03 + (m00 * minor2323 - minor2303 * m02);
    out.row1.y = cofactor11;
    const float cofactor12 = -(minor2301 * m03 + (minor2313 * m00 - minor2303 * m01));
    out.row2.y = cofactor12;
    const float cofactor13 = minor2301 * m02 + (minor2312 * m00 - minor2302 * m01);
    out.row3.y = cofactor13;

    const float minor1303 = m10 * m33 - m13 * m30;
    const float minor1301 = m10 * m31 - m11 * m30;
    const float minor1302 = m10 * m32 - m12 * m30;
    const float minor1312 = m11 * m32 - m12 * m31;
    const float minor1313 = m11 * m33 - m13 * m31;
    const float minor1323 = m12 * m33 - m13 * m32;

    const float cofactor20 = minor1312 * m03 + (minor1323 * m01 - minor1313 * m02);
    out.row0.z = cofactor20;
    const float cofactor21 = -(minor1302 * m03 + (minor1323 * m00 - minor1303 * m02));
    out.row1.z = cofactor21;
    const float cofactor22 = minor1301 * m03 + (minor1313 * m00 - minor1303 * m01);
    out.row2.z = cofactor22;
    const float cofactor23 = -(minor1301 * m02 + (minor1312 * m00 - minor1302 * m01));
    out.row3.z = cofactor23;

    const float minor1201 = m21 * m10 - m20 * m11;
    const float minor1202 = m22 * m10 - m20 * m12;
    const float minor1203 = m23 * m10 - m20 * m13;
    const float minor1212 = m22 * m11 - m21 * m12;
    const float minor1213 = m23 * m11 - m21 * m13;
    const float minor1223 = m12 * m23 - m22 * m13;

    const float cofactor30 = -(minor1212 * m03 + (minor1223 * m01 - minor1213 * m02));
    out.row0.w = cofactor30;
    const float cofactor31 = minor1202 * m03 + (minor1223 * m00 - minor1203 * m02);
    out.row1.w = cofactor31;
    const float cofactor32 = -(minor1201 * m03 + (minor1213 * m00 - m01 * minor1203));
    out.row2.w = cofactor32;
    const float cofactor33 = (minor1212 * m00 - minor1202 * m01) + m02 * minor1201;
    out.row3.w = cofactor33;

    float determinant = out.row1.x * m01 + out.row0.x * m00 + out.row2.x * m02 + out.row3.x * m03;

    if (determinant != 1.0f)
    {
        determinant = 1.0 / determinant;
        out.row0.x = determinant * out.row0.x;
        out.row0.y = determinant * cofactor10;
        out.row0.z = determinant * cofactor20;
        out.row0.w = determinant * cofactor30;
        out.row1.x = determinant * out.row1.x;
        out.row1.y = determinant * cofactor11;
        out.row1.z = determinant * cofactor21;
        out.row1.w = determinant * cofactor31;
        out.row2.x = out.row2.x * determinant;
        out.row2.y = determinant * cofactor12;
        out.row2.z = determinant * cofactor22;
        out.row2.w *= determinant;
        out.row3.x = determinant * out.row3.x;
        out.row3.y = determinant * cofactor13;
        out.row3.z = determinant * cofactor23;
        out.row3.w = cofactor33 * determinant;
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
                delete static_cast<UserPointer *>(user);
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
bool EclipseUmbraScene::ApplyCutoffToMesh(GraphicsStructures::ObjectNodeMesh &meshNode)
{
    Graphics::MaterialObjectInstance *material = meshNode.GetMaterialInstance();
    Graphics::MaterialStateOverride *overrideState = &material->stateOverride;
    meshNode.SetRenderFlag(1u, false);
    if (cutoff >= 1.0f)
    {
        return false;
    }
    if (cutoff <= 0.0f)
    {
        meshNode.SetRenderFlag(1u, true);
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
    meshNode.SetRenderFlag(1u, true);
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
    Umbra::Matrix4x4 inverse;
    Math::Matrix4x4f matrix;
    SetSceneRow(matrix, 0, r.x, u.x, f.x, 0);
    SetSceneRow(matrix, 1, r.y, u.y, f.y, 0);
    SetSceneRow(matrix, 2, r.z, u.z, f.z, 0);
    Vector3f translation(-position.Dot(r), -position.Dot(u), -position.Dot(f));
    SetSceneRow(matrix, 3, translation.x, translation.y, translation.z, 1);
    {
        Math::Matrix4x4f copy = matrix;
        Inverse(inverse, copy);
        camera->setCameraToCellMatrix(inverse);
    }
    float nearPlane = cam->GetNear() < 0.0001f ? 0.0001f : cam->GetNear();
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
        frustum.farPlane = fabs(orthogonal->farDistance);
        frustum.nearPlane = fabs(orthogonal->nearDistance);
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

// FUNCTION: 0x00466F10 ECBase::ECDynArray<Graphics::IRenderableNode *>::GetAt
template Graphics::IRenderableNode **ECBase::ECDynArray<Graphics::IRenderableNode *>::GetAt(unsigned int index);

namespace Renderer
{

// FUNCTION: 0x00466F40
bool EclipseUmbraScene::ApplyCutoffToNode(Graphics::IRenderableNode *node)
{
    using namespace GraphicsStructures;
    if (node->GetMaterialInstance() != 0)
    {
        int kind = node->GetKind();
        if (kind == 1)
        {
            ObjectNodeMesh &mesh = static_cast<ObjectNodeMesh &>(*node);
            if (mesh.GetByte1C9())
            {
                return ApplyCutoffToMesh(mesh);
            }
        }
        else if (kind == 6 || kind == 7 || kind == 0x13 || kind == 0x14)
        {
            ObjectNodeEmitter &emitter = static_cast<ObjectNodeEmitter &>(*node);
            Object *owner = emitter.owner;
            if (owner->GetFlags() & 8)
            {
                emitter.opacity = cutoff;
            }
        }
        else if (kind == 0x16)
        {
            ObjectNodeEmitterGroup &group = static_cast<ObjectNodeEmitterGroup &>(*node);
            Object *owner = group.owner;
            if (owner->GetFlags() & 8)
            {
                group.SetEmitterCutoffOpacity(cutoff);
                return false;
            }
        }
    }
    return false;
}

// FUNCTION: 0x00467000
void EclipseUmbraScene::ClearObjectsVisibleFlag()
{
    SceneObjectList *list = scene->GetObjects();
    SceneObjectList::Cursor cursor;
    for (GraphicsStructures::Object *object = *list->GetFirst(&cursor); object; object = *list->GetNext_0xC(&cursor))
    {
        ClearObjectVisibleFlag(object);
    }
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
    SceneObjectList *list = scene->GetObjects();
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
                (*begin)->SetRenderFlag(0x100, true);
            }
            else
            {
                (*begin)->SetRenderFlag(0x100u, false);
                Graphics::IRenderableNode *node = *begin;
                UmbraBinding *binding = node->umbraBlock;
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
    SceneObjectList *list = scene->GetObjects();
    SceneObjectList::Cursor cursor;
    for (GraphicsStructures::Object *object = *list->GetFirst(&cursor); object != 0;
         object = *list->GetNext_0xC(&cursor))
    {
        Graphics::IRenderableNode **begin;
        Graphics::IRenderableNode **end;
        Graphics::IRenderable *renderable = object;
        RenderableNodes *nodes = renderable->GetRenderableNodes();
        for (nodes->GetRange(&begin, &end); begin < end; ++begin)
        {
            if ((*begin)->GetKind() == 1)
            {
                GraphicsStructures::ObjectNodeMesh *mesh = static_cast<GraphicsStructures::ObjectNodeMesh *>(*begin);
                if (mesh->GetByte1CA())
                {
                    UmbraBinding *binding = (*begin)->umbraBlock;
                    if (binding != 0 && binding->enabled)
                    {
                        binding->object->set(0, value);
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x004672D0
EclipseUmbraScene::~EclipseUmbraScene()
{
    unitSphereModel->release();
    unitSphereModel = 0;
    camera->release();
    camera = 0;
    cameraCell->release();
    cameraCell = 0;
    shadowCell->release();
    shadowCell = 0;
    unk20->release();
    EclipseUmbraCommander *commander = umbraCommander;
    unk20 = 0;
    if (commander != 0)
    {
        delete commander;
    }
    umbraCommander = 0;
}

} // namespace Renderer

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
        if (x < 0.001f)
        {
            minimum = minimumExtent;
            matrix.m00 = minimum;
        }
        else
        {
            matrix.m00 = x;
            minimum = minimumExtent;
        }
        double y = static_cast<float>(upper.y - lower.y);
        if (y < 0.001f)
            matrix.m11 = minimum;
        else
            matrix.m11 = y;
        double z = static_cast<float>(upper.z - lower.z);
        matrix.m22 = z < 0.001f ? minimum : z;
        matrix.m30 = lower.x;
        matrix.m31 = lower.y;
        matrix.m32 = lower.z;
        matrix.m33 = 1.0f;
        object->setObjectToCellMatrix(matrix.m);
    }
}

// FUNCTION: 0x00467380
void Renderer::EclipseUmbraScene::UpdateEmitters()
{
    GraphicsStructures::ObjectNodeEmitter **begin;
    GraphicsStructures::ObjectNodeEmitter **end;
    unsigned long now = GetTickCount();
    unsigned long elapsedTicks = now - lastEmitterUpdate;
    const unsigned long &ticks = elapsedTicks;
    double elapsed = static_cast<float>(ticks) * static_cast<double>(0.001f);
    if (elapsed > 0.1f)
        elapsed = 0.1f;
    lastEmitterUpdate = now;
    float fadeStep = elapsed;
    emitters.GetRange(&begin, &end);
    for (; begin < end; ++begin)
    {
        GraphicsStructures::ObjectNodeEmitter *node = *begin;
        if (node->flags & 0x200)
            continue;
        UmbraBinding *binding = node->umbraBlock;
        Umbra::Object *object = binding->object;
        if (!object)
            continue;
        node->UpdateDistanceFade(fadeStep);
        Math::AABB *bounds;
        if (node->boundsComputed && (bounds = &node->collision) != 0)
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
    int kind = node->GetKind();
    switch (kind)
    {
    case 6:
    case 7:
        emitters.RemoveValue(&static_cast<GraphicsStructures::ObjectNodeEmitter &>(*node));
        break;
    }
    UmbraBinding *binding = node->umbraBlock;
    if (binding != 0)
    {
        Umbra::ReferenceCount *ref = binding->object;
        if (ref != 0)
        {
            delete static_cast<UserPointer *>(ref->getUserPointer());
            ref->setUserPointer(0);
            ref->release();
        }
        ReleaseUmbraBinding(node->umbraBlock);
        Umbra::ReferenceCount *ref8 = node->umbraBlock->ref8;
        if (ref8 != 0)
        {
            ref8->release();
        }
        delete node->umbraBlock;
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
        Umbra::ReferenceCount *ref = binding->object;
        if (ref != 0)
        {
            delete static_cast<UserPointer *>(ref->getUserPointer());
            ref->setUserPointer(0);
            ref->release();
        }
        ReleaseUmbraBinding(static_cast<UmbraBinding *>(object->umbraProxy));
        delete static_cast<UmbraBinding *>(object->umbraProxy);
        object->umbraProxy = 0;
        return;
    }
    RenderableNodes *nodes = object->GetRenderableNodes();
    for (unsigned int index = 0; index < nodes->size(); ++index)
    {
        RemoveNode((*nodes)[index]);
    }
}

// FUNCTION: 0x00467750
EclipseUmbraScene::EclipseUmbraScene(Graphics::ISceneInstance *owner)
    : scene(owner), viewPosition(0.0f, 0.0f, 0.0f), cutoff(1.0f), cutoffEnabled(1), renderingSuspended(0), unk50(0),
      emitters(0), lastEmitterUpdate(0)
{
    umbraCommander = new EclipseUmbraCommander(this);
    cameraCell = Umbra::Cell::create();
    shadowCell = Umbra::Cell::create();
    unk20 = Umbra::Cell::create();
    camera = Umbra::Camera::create();
    camera->setBitMask(1);
    camera->setCell(cameraCell);
    Vector3 center;
    center.x = center.y = center.z = 0.0f;
    Umbra::Matrix4x4 transform;
    memcpy(&transform, Math::Matrix4x4f::GetIdentity(), sizeof(transform));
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
    proxy->setUserPointer(user);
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
    proxy->setUserPointer(user);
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
            node->GetMaterialInstance() && (node->GetMaterialInstance()->GetCategories() & s_nonOpaquePassMask) != 0;
        bool excluded = node->GetMaterialInstance() && (node->GetMaterialInstance()->GetCategories() & gui3dMask) != 0;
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
            world = *mesh->GetWorldMatrix();
            Math::Matrix4x4f transposed;
            Math::Matrix4x4f transform = *world.Transpose(&transposed);
            object->setObjectToCellMatrix(transform.m);
            if (mesh->slot08() && !mesh->IsWorldPlacementBaked() &&
                (static_cast<GraphicsStructures::Object *>(node->GetOwnerRenderable())->GetFlags() & 0x10000))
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
        world = *node->GetWorldMatrix();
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
        if (node->GetOwnerRenderable() &&
            (static_cast<GraphicsStructures::Object *>(node->GetOwnerRenderable())->GetFlags() & 0x40) &&
            node->GetBoundingSphere())
        {
            Math::Sphere *sphere = node->GetBoundingSphere();
            Vector3f scale(GetRadius(sphere), GetRadius(sphere), GetRadius(sphere));
            Math::Matrix4x4f scaled;
            Math::Matrix4x4f::FromScale(&scaled, &scale.x);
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
        ((static_cast<GraphicsStructures::Object *>(node->GetOwnerRenderable())->GetFlags() & 0x1000) ||
         (static_cast<GraphicsStructures::Object *>(node->GetOwnerRenderable())->GetFlags() & 0x200)))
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
    binding->ref4 = secondary;
    binding->object = object;
    binding->ref8 = model;
    binding->enabled = enabled;
    node->umbraBlock = binding;
}

// FUNCTION: 0x00467FF0
void EclipseUmbraScene::AddObject(Graphics::IBaseObject *objectInterface)
{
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
        binding->ref4 = second;
        binding->ref8 = 0;
        first->set(8, true);
        second->set(8, false);
        binding->enabled = true;
        object->umbraProxy = binding;
        object->SyncUmbraProxyVisibility();

        Graphics::IRenderableNode **begin, **end;
        object->GetRenderableNodes()->GetRange(&begin, &end);
        for (; begin < end; ++begin)
        {
            Graphics::IRenderableNode *node = *begin;
            if (node->GetKind() == 0x15)
            {
                AddNode(node);
            }
            Graphics::MaterialObjectInstance *material = node->GetMaterialInstance();
            if (!(material->GetCategories() & s_nonOpaquePassMask))
            {
                node->SetRenderFlag(8, true);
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
            AddNode((*nodes)[i]);
        }
        Graphics::IRenderableNode **begin, **end;
        nodes->GetRange(&begin, &end);
        for (; begin < end; ++begin)
        {
            if (ApplyCutoffToNode(*begin))
            {
                Graphics::IRenderableNode *node = *begin;
                node->SetRenderFlag(0x100, true);
            }
        }
    }
}

} // namespace Renderer
