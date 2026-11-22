#include "../../include/GraphicsStructures/SpeedTreeInstance.h"
// These independently verified headers carry different supporting declarations.
#define Matrix4x4f ShapeMatrix4x4f
#include "Physics/ShapePrototype.h"
#undef Matrix4x4f
#define IMemoryFootprint SphereMemoryFootprint
#define ShapePrototype SphereShapeBase
#include "Physics/SphereShapePrototype.h"
#undef ShapePrototype
#undef IMemoryFootprint
#define IMemoryFootprint CapsuleMemoryFootprint
#define ShapePrototype CapsuleShapeBase
#define Vec4f CapsuleVec4f
#include "Physics/CapsuleShapePrototype.h"
#undef Vec4f
#undef ShapePrototype
#undef IMemoryFootprint
#define IMemoryFootprint RigidBodyMemoryFootprint
#define ShapePrototype RigidBodyShapeBase
#define wstring RigidBodyWstring
#include "Physics/RigidBodyPrototype.h"
#undef wstring
#undef ShapePrototype
#undef IMemoryFootprint
#define IMemoryFootprint BoxMemoryFootprint
#define ShapePrototype BoxShapeBase
#define Vec4f BoxVec4f
#include "Physics/BoxShapePrototype.h"
#undef Vec4f
#undef ShapePrototype
#undef IMemoryFootprint

class CSpeedWind {
public:
    ~CSpeedWind();
};

extern float g_treeLodDistances;

extern float DAT_00bf73e4;

extern float DAT_00bf73e8;

extern float DAT_00bf73ec;

namespace Math {
float __cdecl FastSqrt(float x);
}

namespace Math {
__forceinline Vector4f operator-(const Vector4f& a, const Vector4f& b)
{
    return Vector4f(_mm_sub_ps(a.v, b.v));
}
}

namespace Math {
__forceinline Vector4f operator+(const Vector4f& a, const Vector4f& b)
{
    return Vector4f(_mm_add_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x)));
}
}

namespace Math {
__forceinline Vector4f operator*(const Vector4f& a, double s)
{
    Vector4f r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}
}

namespace Math {
__forceinline Vector4f operator*(const Vector4f& a, float s)
{
    Vector4f r;
    r.x = s * a.x;
    r.y = s * a.y;
    r.z = s * a.z;
    return r;
}
}

using namespace Math;

void* __cdecl operator_new(unsigned int size);

inline void* operator new(unsigned int size) { return operator_new(size); }

struct __declspec(align(16)) V3 { float x, y, z; __forceinline void Set(float a, float b, float c) { x = a; y = b; z = c; } };

struct V4 { float x, y, z, w; __forceinline void Set(float a, float b, float c) { x = a; y = b; z = c; } };

struct __declspec(align(16)) A16 { float v[4]; };




namespace Eclipse {
class IGraphicsInternal { public: void RegisterObject(unsigned int obj); };
}






extern "C" {
    __int64 __cdecl _time64(__int64 *timer);
    void __cdecl srand(unsigned int seed);
    int __cdecl rand();
}

unsigned int GraphicsStructures::SpeedTreeInstance::s_windCounter;

// From src/Rendering/0x0052CD60_GraphicsStructures_SpeedTreeInstance_SetLod.cpp
// FUNCTION: 0x0052CD60
void GraphicsStructures::SpeedTreeInstance::SetLod(float lod)
{
    this->lod = lod;
    if (lod <= 0.0f) {
        drawBillboard = true;
        billboardFade = 1.0f;
        return;
    }
    CSpeedTreeRT::SLodValues s;
    model->GetLodValues(&s, lod);
    kindAlpha[0] = s.kindAlpha0;
    kindAlpha[1] = s.kindAlpha1;
    branchLod = s.branchLod;
    int f = s.frondLod - 1; int zero = 0; frondLod = f < zero ? zero : f;
    if (s.leaf0 > -1) {
        leafLod[0] = s.leaf0;
        kindAlpha[2] = s.kindAlpha2;
    } else {
        leafLod[0] = -1;
    }
    if (s.leaf1 > -1) {
        leafLod[1] = s.leaf1;
        kindAlpha[3] = s.kindAlpha3;
    } else {
        leafLod[1] = -1;
    }
    float fade = s.fade;
    billboardFade = fade;
    bool on;
    if (fade > 0.0f) {
        on = true;
    } else {
        on = false;
    }
    drawBillboard = on;
}

// From src/Rendering/0x0052CE50_GraphicsStructures_SpeedTreeInstance_WriteBillboardLod.cpp
// FUNCTION: 0x0052CE50
void GraphicsStructures::SpeedTreeInstance::WriteBillboardLod(void* vertices)
{
    float* v = (float*)vertices;
    v[0x1C / 4] = billboardFade;
    v[0x6C / 4] = billboardFade;
    v[0xBC / 4] = billboardFade;
    v[0x10C / 4] = billboardFade;
}

// From src/Rendering/0x0052CE80_GraphicsStructures_SpeedTreeInstance_GetKindLod.cpp
// FUNCTION: 0x0052CE80
void GraphicsStructures::SpeedTreeInstance::GetKindLod(int kind, int* level, float* alpha, int slot)
{
    switch (kind) {
    case 1:
        *level = branchLod;
        *alpha = kindAlpha[0] / 255.0;
        return;
    case 2:
        *level = frondLod;
        *alpha = kindAlpha[1] / 255.0;
        return;
    case 4:
    case 8:
        *level = leafLod[slot];
        *alpha = kindAlpha[slot + 2] / 255.0;
        return;
    }
}

// From src/Rendering/0x0052CF20_GraphicsStructures_SpeedTreeInstance_IsActive.cpp
// FUNCTION: 0x0052CF20
bool GraphicsStructures::SpeedTreeInstance::IsActive()
{
    return unk8;
}

// From src/Rendering/0x0052CF30_GraphicsStructures_SpeedTreeInstance_IsVisible.cpp
// FUNCTION: 0x0052CF30
bool GraphicsStructures::SpeedTreeInstance::IsVisible()
{
    return visible;
}

// From src/Rendering/0x0052CF40_GraphicsStructures_SpeedTreeInstance_SetVisible.cpp
// FUNCTION: 0x0052CF40
void GraphicsStructures::SpeedTreeInstance::SetVisible(bool visible)
{
    if (visible) {
        flags |= 2;
        return;
    }
    flags &= 0xfffffffd;
}

// From src/Rendering/0x0052CF60_GraphicsStructures_SpeedTreeInstance_ReleasePhysics.cpp
// FUNCTION: 0x0052CF60
void GraphicsStructures::SpeedTreeInstance::ReleasePhysics()
{
    if (physicsScene != 0) {
        if (physicsActor != 0) {
            physicsScene->vf14(physicsActor);
            physicsActor = 0;
        }
        if (physicsScene != 0) {
            physicsScene->vf00(1);
        }
        physicsScene = 0;
    }
    if (simulatableNode != 0) {
        delete simulatableNode;
        simulatableNode = 0;
    }
}

// From src/Rendering/0x0052E0D0_GraphicsStructures_SpeedTreeInstance_SpeedTreeInstance.cpp
// FUNCTION: 0x0052E0D0
GraphicsStructures::SpeedTreeInstance::~SpeedTreeInstance()
{
    ReleasePhysics();
    CSpeedWind* w = (CSpeedWind*)ownedBuffer;
    if (w != 0) {
        w->~CSpeedWind();
        operator delete(w);
        ownedBuffer = 0;
    }
}

// From src/Rendering/0x0052E150_GraphicsStructures_SpeedTreeInstance_FindSimulatableNodeByName.cpp
// FUNCTION: 0x0052E150
void* GraphicsStructures::SpeedTreeInstance::FindSimulatableNodeByName(void* unused)
{
    return simulatableNode;
}

// From src/Rendering/0x0052E160_GraphicsStructures_SpeedTreeInstance_GetBillboardParams.cpp
// FUNCTION: 0x0052E160
void GraphicsStructures::SpeedTreeInstance::GetBillboardParams(float* outPosition, float* outYaw, float* outScale, float* outTint, int* drawDistance)
{
    *(__m128*)outPosition = *(__m128*)&position;
    *outYaw = yaw;
    *outScale = scale;
    float fVar1 = tint.y;
    float fVar2 = tint.z;
    float fVar3 = tint.w;
    *outTint = tint.x;
    outTint[1] = fVar1;
    outTint[2] = fVar2;
    outTint[3] = fVar3;
    *drawDistance = (int)(char)drawDistanceStep;
}

// From src/Rendering/0x0052E1D0_GraphicsStructures_SpeedTreeInstance_SetTint.cpp
// FUNCTION: 0x0052E1D0
void GraphicsStructures::SpeedTreeInstance::SetTint(const float* tint)
{
    Math::Vector4f v(tint[0], tint[1], tint[2], tint[3]);
    this->tint = v;
    this->tintFrond = v;
    this->tintLeaf = v;
}

// From src/Rendering/0x0052E260_GraphicsStructures_SpeedTreeInstance_SetLodDistances.cpp
// FUNCTION: 0x0052E260
void GraphicsStructures::SpeedTreeInstance::SetLodDistances()
{
    static const float s_maxLodSize = 30.0f;
    static const double s_sizeRange = 28.0;
    static const float s_nearDistanceScaleByDrawDistance[4] = { 1.0f, 1.5f, 2.0f, 0.001f };
    static const float s_farDistanceScaleByDrawDistance[4] = { 1.0f, 1.5f, 2.0f, 0.004f };

    float fVar1 = size;
    float local8 = (fVar1 > 2.0f) ? fVar1 : 2.0f;
    if (local8 < 30.0) {
        if (!(fVar1 > 2.0f)) {
            fVar1 = 2.0f;
        }
    } else {
        fVar1 = s_maxLodSize;
    }
    int iVar2 = drawDistanceStep * 4;
    float t = (float)(((double)fVar1 - 2.0) / s_sizeRange);
    float nearLerp = (DAT_00bf73e4 - g_treeLodDistances) * t + g_treeLodDistances;
    float nearD = nearLerp * *(float*)((char*)s_nearDistanceScaleByDrawDistance + iVar2);
    float farLerp = (DAT_00bf73ec - DAT_00bf73e8) * t + DAT_00bf73e8;
    float farD = farLerp * *(float*)((char*)s_farDistanceScaleByDrawDistance + iVar2);
    nearDistanceSquared = nearD * nearD;
    farDistanceSquared = farD * farD;
}

// From src/Rendering/0x0052E350_GraphicsStructures_SpeedTreeInstance_DetachFromPhysicsScene.cpp
// FUNCTION: 0x0052E350
bool GraphicsStructures::SpeedTreeInstance::DetachFromPhysicsScene(void* scene)
{
    ReleasePhysics();
    return true;
}

// From src/Rendering/0x0052E360_GraphicsStructures_SpeedTreeInstance_UpdateBoundingSphere.cpp
// FUNCTION: 0x0052E360
void GraphicsStructures::SpeedTreeInstance::UpdateBoundingSphere()
{
    float box[6];
    ((CSpeedTreeRT*)model)->GetBoundingBox(box);
    Vector4f mn(box[0], box[1], box[2]);
    Vector4f mx(box[3], box[4], box[5]);
    Vector4f half = (mx - mn) * 0.5;
    _mm_store_ps(&sphereCenter.x, (position + (mn + half) * scale).v);
    Vector4f e = half * scale;
    size = FastSqrt(e.x * e.x + e.y * e.y + e.z * e.z);
}

// From src/Rendering/0x0052E490_GraphicsStructures_SpeedTreeInstance_UpdateYawVector.cpp
// FUNCTION: 0x0052E490
void GraphicsStructures::SpeedTreeInstance::UpdateYawVector()
{
    float angle = yaw;
    float zero = 0.0f;
    if (angle < zero) {
        angle = (float)fmod((double)angle, 6.2831854820251465) + 6.2831854820251465;
    }
    float s;
    float c;
    DAO_SinCos(angle, &s, &c);
    yawVector[0] = s;
    yawVector[1] = c;
    yawVector[2] = -s;
    yawVector[3] = 0.0f;
}

// From src/Rendering/0x005313C0_GraphicsStructures_SpeedTreeInstance_SetDrawDistance.cpp
// FUNCTION: 0x005313C0
void GraphicsStructures::SpeedTreeInstance::SetDrawDistance(unsigned char step)
{
    drawDistanceStep = step;
    SetLodDistances();
}

// From src/Rendering/0x005313E0_GraphicsStructures_SpeedTreeInstance_CreatePhysicsActor.cpp
// FUNCTION: 0x005313E0
void GraphicsStructures::SpeedTreeInstance::CreatePhysicsActor()
{
    if (physicsScene && !physicsActor) {
        int n = model->GetNumCollisionObjects();
        if (n != 0) {
            struct { Physics::RigidBodyPrototype proto; char reserved[8]; } storage;
            Physics::RigidBodyPrototype& proto = storage.proto;
            V4 p;
            float dim[3];
            int type;
            V3 dims;
            float pos[3];
            float rot[3];
            A16 q2;
            A16 q;
            dims.x = 0.0f;
            dims.y = 0.0f;
            dims.z = 0.0f;
            Physics::ShapePrototype* shape = 0;
            proto.tail.i50 = 2;
            proto.tail.i60 = 5;
            for (int i = 0; i < n; i++) {
                model->GetCollisionObject(i, &type, pos, dim, rot);
                switch (type) {
                case 2: {
                    dims.Set(scale * dim[0], scale * dim[1], scale * dim[2]);
                    shape = (Physics::ShapePrototype*)new Physics::BoxShapePrototype(&dims.x);
                    break;
                }
                case 0:
                    shape = (Physics::ShapePrototype*)new Physics::SphereShapePrototype(scale * dim[0]);
                    break;
                case 1:
                    shape = (Physics::ShapePrototype*)new Physics::CapsuleShapePrototype(scale * dim[0], scale * dim[1]);
                    break;
                }
                if (shape) {
                    p.Set(scale * pos[0], scale * pos[1], scale * pos[2]);
                    p.w = 1.0f;
                    shape->SetPose(*(const IntVec4*)&p, *(const Vec4*)Quaternion::FromYawPitchRoll((Quaternion*)&q, (float)(rot[0] * 0.017453279346227646), (float)(rot[1] * 0.017453279346227646), (float)(rot[2] * 0.017453279346227646)));
                    shape->unkD0 = 0x1001020;
                    ((Eclipse::IGraphicsInternal*)&proto)->RegisterObject((unsigned)shape);
                    shape = 0;
                }
            }
            Quaternion::FromYawPitchRoll((Quaternion*)&q2, 0.0f, 0.0f, yaw);
            p.x = position.x;
            p.y = position.y;
            p.z = position.z;
            p.w = 1.0f;
            __declspec(align(16)) Math::VectorUA4f vec(&p);
            simulatableNode = new CInstancePhysicsNode((CInstance*)this, *(const Math::Vector3f*)&vec, &q2);
            PhysicsScene* scene = physicsScene;
            CSpeedTreeRT* tree = model;
            char* name = (char*)tree + 0x1c8;
            physicsActor = scene->Create(&proto, name, 0);
            UpdateBoundingSphere();
        }
    }
}

// From src/Rendering/0x005317A0_GraphicsStructures_SpeedTreeInstance_UpdateRenderTransform.cpp
// FUNCTION: 0x005317A0
void GraphicsStructures::SpeedTreeInstance::UpdateRenderTransform()
{
    UpdateBoundingSphere();
    if (physicsActor != 0) {
        Math::Matrix4x4f m;
        Quaternion q;
        Quaternion::FromYawPitchRoll(&q, 0.0f, 0.0f, yaw);
        Math::Matrix4x4f::FromQuaternionTranslation(&m, &q, &position);
        physicsActor->Slot3(&m);
    }
}

// From src/Rendering/0x00531810_GraphicsStructures_SpeedTreeInstance_SetPosition.cpp
// FUNCTION: 0x00531810
void GraphicsStructures::SpeedTreeInstance::SetPosition(void* pos)
{
    __m128 v = _mm_load_ps((float*)pos);
    _mm_store_ps((float*)&position, v);
    UpdateRenderTransform();
    UpdateYawVector();
}

// From src/Rendering/0x00531840_GraphicsStructures_SpeedTreeInstance_SetOrientation.cpp
// FUNCTION: 0x00531840
void GraphicsStructures::SpeedTreeInstance::SetOrientation(void* quaternion)
{
    yaw = (float)(Quaternion::Yaw(quaternion) * 0.017453279346227646);
    UpdateRenderTransform();
    UpdateYawVector();
}

// From src/Rendering/0x00531870_GraphicsStructures_SpeedTreeInstance_SetScale.cpp
// FUNCTION: 0x00531870
void GraphicsStructures::SpeedTreeInstance::SetScale(float s)
{
    scale = s;
    if (physicsActor != 0) {
        physicsScene->vf14(physicsActor);
        SimulatableNode* node = simulatableNode;
        if (node != 0) {
            delete node;
        }
        physicsActor = 0;
        simulatableNode = 0;
        CreatePhysicsActor();
    }
    UpdateBoundingSphere();
    SetLodDistances();
    UpdateYawVector();
}

// From src/Rendering/0x005318E0_GraphicsStructures_SpeedTreeInstance_BuildBillboardData.cpp
// FUNCTION: 0x005318E0
void GraphicsStructures::SpeedTreeInstance::BuildBillboardData(void* out, unsigned short id)
{
    billboardId = id;
    model->FillBillboardInstance(this, out);
}

// From src/Rendering/0x00531D00_GraphicsStructures_SpeedTreeInstance_SpeedTreeInstance.cpp
// FUNCTION: 0x00531D00
GraphicsStructures::SpeedTreeInstance::SpeedTreeInstance(SpeedTreeModel* m, int id) : model(m), flags(3), serial(id), ownedBuffer(0), yaw(0), scale(1), windMatrixOffset(0), drawBillboard(0), billboardFade(1), lod(0), branchLod(0), frondLod(0), physicsScene(0), physicsActor(0), simulatableNode(0), billboardId(0xffff)
{

    unsigned int counter = s_windCounter;
    slotIndex = counter % 5;
    (volatile float&)tint.x = 1.0;
    tint.y = 1.0;
    s_windCounter = counter + 1;
    tint.z = 1.0;
    tint.w = 1.0;
    tintFrond.x = 1.0;
    tintFrond.y = 1.0;
    tintFrond.z = 1.0;
    tintFrond.w = 1.0;
    tintLeaf.x = 1.0;
    tintLeaf.y = 1.0;
    tintLeaf.z = 1.0;
    tintLeaf.w = 1.0;
    srand((unsigned int)_time64(0));
    windMatrixOffset = (float)(rand() % 10) / 10.0;
    SetDrawDistance(0);
    UpdateYawVector();
}

// From src/Rendering/0x00531E90_GraphicsStructures_SpeedTreeInstance_AttachToPhysicsScene.cpp
// FUNCTION: 0x00531E90
bool GraphicsStructures::SpeedTreeInstance::AttachToPhysicsScene(void* scene)
{
    if (scene == 0) {
        return false;
    }
    PhysicsScene* s = (PhysicsScene*)scene;
    if (s->vf94()) {
        return false;
    }
    void* newScene = s->vf04(&position, this);
    if (physicsScene != 0) {
        if (physicsActor != 0) {
            physicsScene->vf14(physicsActor);
        }
        if (physicsScene != 0) {
            physicsScene->vf00(1);
        }
        physicsScene = 0;
    }
    physicsScene = (PhysicsScene*)newScene;
    CreatePhysicsActor();
    return true;
}
