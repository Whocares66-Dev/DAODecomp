#include "Physics/PhysicsObject.h"
#include "GraphicsStructures/SpeedTreeInstance.h"
#include "SpeedTree.h"
#include "Physics/ShapePrototype.h"
#include "Physics/SphereShapePrototype.h"
#include "Physics/CapsuleShapePrototype.h"
#include "Physics/RigidBodyPrototype.h"
#include "Physics/IPhysicsScene.h"
#include "Physics/BoxShapePrototype.h"
#include "Stub.h"

class CSpeedWind
{
  public:
    ~CSpeedWind();
};

extern float g_treeLodDistances;

extern float DAT_00bf73e4;

extern float DAT_00bf73e8;

extern float DAT_00bf73ec;

namespace Math
{
float __cdecl FastSqrt(float x);
}

namespace Math
{
__forceinline Vector4f operator-(const Vector4f &a, const Vector4f &b)
{
    Vector4f r;
    r.v = _mm_sub_ps(a.v, b.v);
    return r;
}
} // namespace Math

namespace Math
{
__forceinline Vector4f operator+(const Vector4f &a, const Vector4f &b)
{
    Vector4f r;
    r.v = _mm_add_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x));
    return r;
}
} // namespace Math

namespace Math
{
__forceinline Vector4f operator*(const Vector4f &a, double s)
{
    Vector4f r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}
} // namespace Math

namespace Math
{
__forceinline Vector4f operator*(const Vector4f &a, float s)
{
    Vector4f r;
    r.x = s * a.x;
    r.y = s * a.y;
    r.z = s * a.z;
    return r;
}
} // namespace Math

using namespace Math;

void *__cdecl operator_new(unsigned int size);

inline void *operator new(unsigned int size)
{
    return operator_new(size);
}

struct __declspec(align(16)) V3
{
    float x, y, z;
    __forceinline void Set(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};

struct V4
{
    float x, y, z, w;
    __forceinline void Set(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};

struct __declspec(align(16)) A16
{
    float v[4];
};

#include "Eclipse/IGraphicsInternal.h"
extern "C"
{
    __int64 __cdecl _time64(__int64 *timer);
    void __cdecl srand(unsigned int seed);
    int __cdecl rand();
}

unsigned int GraphicsStructures::SpeedTreeInstance::s_windCounter;

// From
// src/Rendering/0x0052E260_GraphicsStructures_SpeedTreeInstance_SetLodDistances.cpp
// FUNCTION: 0x0052E260
void GraphicsStructures::SpeedTreeInstance::SetLodDistances()
{
    static const float s_maxLodSize = 30.0f;
    static const double s_sizeRange = 28.0;
    static const float s_nearDistanceScaleByDrawDistance[4] = {1.0f, 1.5f, 2.0f, 0.001f};
    static const float s_farDistanceScaleByDrawDistance[4] = {1.0f, 1.5f, 2.0f, 0.004f};

    float fVar1 = size;
    float local8 = (fVar1 > 2.0f) ? fVar1 : 2.0f;
    if (local8 < 30.0)
    {
        if (!(fVar1 > 2.0f))
        {
            fVar1 = 2.0f;
        }
    }
    else
    {
        fVar1 = s_maxLodSize;
    }
    int iVar2 = drawDistanceStep * 4;
    float t = (float)(((double)fVar1 - 2.0) / s_sizeRange);
    float nearLerp = (DAT_00bf73e4 - g_treeLodDistances) * t + g_treeLodDistances;
    float nearD = nearLerp * *(float *)((char *)s_nearDistanceScaleByDrawDistance + iVar2);
    float farLerp = (DAT_00bf73ec - DAT_00bf73e8) * t + DAT_00bf73e8;
    float farD = farLerp * *(float *)((char *)s_farDistanceScaleByDrawDistance + iVar2);
    nearDistanceSquared = nearD * nearD;
    farDistanceSquared = farD * farD;
}

// From
// src/Rendering/0x005313C0_GraphicsStructures_SpeedTreeInstance_SetDrawDistance.cpp
// FUNCTION: 0x005313C0
void GraphicsStructures::SpeedTreeInstance::SetDrawDistance(int step)
{
    drawDistanceStep = static_cast<unsigned char>(step);
    SetLodDistances();
}

// From
// src/Rendering/0x005313E0_GraphicsStructures_SpeedTreeInstance_CreatePhysicsActor.cpp
// FUNCTION: 0x005313E0
void GraphicsStructures::SpeedTreeInstance::CreatePhysicsActor()
{
    if (physicsObject && !physicsActor)
    {
        int n = model->GetNumCollisionObjects();
        if (n != 0)
        {
            Physics::RigidBodyPrototype proto;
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
            Physics::ShapePrototype *shape = 0;
            proto.bodyType = 2;
            proto.collisionGroup = 5;
            for (int i = 0; i < n; i++)
            {
                model->GetCollisionObject(i, &type, pos, dim, rot);
                switch (type)
                {
                case 2: {
                    dims.Set(scale * dim[0], scale * dim[1], scale * dim[2]);
                    shape = new Physics::BoxShapePrototype(&dims.x);
                    break;
                }
                case 0:
                    shape = new Physics::SphereShapePrototype(scale * dim[0]);
                    break;
                case 1:
                    shape = new Physics::CapsuleShapePrototype(scale * dim[0], scale * dim[1]);
                    break;
                }
                if (shape)
                {
                    p.Set(scale * pos[0], scale * pos[1], scale * pos[2]);
                    p.w = 1.0f;
                    shape->SetPose(*(const IntVec4 *)&p,
                                   *(const Math::Vec4a *)SpeedTree::QuaternionFromAngles(
                                       (Quaternion *)&q, (float)(rot[0] * 0.017453279346227646),
                                       (float)(rot[1] * 0.017453279346227646), (float)(rot[2] * 0.017453279346227646)));
                    shape->collisionMask = 0x1001020;
                    ((Eclipse::IGraphicsInternal *)&proto)
                        ->Eclipse::IGraphicsInternal::RegisterObject((Graphics::IBaseObject *)shape);
                    shape = 0;
                }
            }
            SpeedTree::QuaternionFromAngles((Quaternion *)&q2, 0.0f, 0.0f, yaw);
            p.x = position.x;
            p.y = position.y;
            p.z = position.z;
            p.w = 1.0f;
            __declspec(align(16)) Math::VectorUA4f vec(&p);
            simulatableNode = new CInstancePhysicsNode((CInstance *)this, *(const Math::Vector3f *)&vec, &q2);
            Physics::PhysicsObject *object = physicsObject;
            CSpeedTreeRT *tree = model;
            const ECBase::ECString &name = *reinterpret_cast<const ECBase::ECString *>((char *)tree + 0x1c8);
            physicsActor = object->CreateActor(&proto, name, false);
            UpdateBoundingSphere();
        }
    }
}

// From
// src/Rendering/0x005317A0_GraphicsStructures_SpeedTreeInstance_UpdateRenderTransform.cpp
// FUNCTION: 0x005317A0
void GraphicsStructures::SpeedTreeInstance::UpdateRenderTransform()
{
    UpdateBoundingSphere();
    if (physicsActor != 0)
    {
        Math::Matrix4x4f m;
        Quaternion q;
        SpeedTree::QuaternionFromAngles(&q, 0.0f, 0.0f, yaw);
        Math::Matrix4x4f::FromQuaternionTranslation(&m, &q, &position);
        physicsActor->SetGlobalPose((const float *)&m);
    }
}

// From
// src/Rendering/0x00531810_GraphicsStructures_SpeedTreeInstance_SetPosition.cpp
// FUNCTION: 0x00531810
void GraphicsStructures::SpeedTreeInstance::SetPosition(void *pos)
{
    __m128 v = _mm_load_ps((float *)pos);
    _mm_store_ps((float *)&position, v);
    UpdateRenderTransform();
    UpdateYawVector();
}

// From
// src/Rendering/0x00531840_GraphicsStructures_SpeedTreeInstance_SetOrientation.cpp
// FUNCTION: 0x00531840
void GraphicsStructures::SpeedTreeInstance::SetOrientation(Quaternion *quaternion)
{
    yaw = (float)(Quaternion::Yaw(quaternion) * 0.017453279346227646);
    UpdateRenderTransform();
    UpdateYawVector();
}

// From
// src/Rendering/0x00531870_GraphicsStructures_SpeedTreeInstance_SetScale.cpp
// FUNCTION: 0x00531870
void GraphicsStructures::SpeedTreeInstance::SetScale(float s)
{
    scale = s;
    if (physicsActor != 0)
    {
        physicsObject->ReleaseActor(physicsActor);
        SimulatableNode *node = simulatableNode;
        if (node != 0)
        {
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

// From
// src/Rendering/0x005318E0_GraphicsStructures_SpeedTreeInstance_BuildBillboardData.cpp
// FUNCTION: 0x005318E0
void GraphicsStructures::SpeedTreeInstance::BuildBillboardData(void *out, unsigned short id)
{
    billboardId = id;
    model->FillBillboardInstance(this, out);
}

// From
// src/Rendering/0x00531D00_GraphicsStructures_SpeedTreeInstance_SpeedTreeInstance.cpp
// FUNCTION: 0x00531D00
GraphicsStructures::SpeedTreeInstance::SpeedTreeInstance(SpeedTreeModel *m, int id)
    : model(m), flags(3), serial(id), ownedBuffer(0), yaw(0), scale(1), windMatrixOffset(0), drawBillboard(0),
      billboardFade(1), lod(0), branchLod(0), frondLod(0), physicsObject(0), physicsActor(0), simulatableNode(0),
      billboardId(0xffff)
{
    reinterpret_cast<Stub *>(field120)->ClearDword_0x0();
    unsigned int counter = s_windCounter;
    slotIndex = counter % 5;
    (volatile float &)tint.x = 1.0;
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

// From
// src/Rendering/0x00531E90_GraphicsStructures_SpeedTreeInstance_AttachToPhysicsScene.cpp
// FUNCTION: 0x00531E90
bool GraphicsStructures::SpeedTreeInstance::AttachToPhysicsScene(void *scene)
{
    if (scene == 0)
    {
        return false;
    }
    Physics::IPhysicsScene *s = (Physics::IPhysicsScene *)scene;
    if (s->IsStaticPhysicsLoaded())
    {
        return false;
    }
    Physics::PhysicsObject *newObject = s->CreatePhysicsObject((const float *)&position, this);
    if (physicsObject != 0)
    {
        if (physicsActor != 0)
        {
            physicsObject->ReleaseActor(physicsActor);
        }
        delete physicsObject;
        physicsObject = 0;
    }
    physicsObject = newObject;
    CreatePhysicsActor();
    return true;
}
