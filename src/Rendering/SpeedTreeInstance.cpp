#include "Physics/PhysicsObject.h"
#include "GraphicsStructures/SpeedTreeInstance.h"
#include "SpeedTree.h"
#include "Physics/ShapePrototype.h"
#include "Physics/SphereShapePrototype.h"
#include "Physics/CapsuleShapePrototype.h"
#include "Physics/RigidBodyPrototype.h"
#include "Physics/IPhysicsScene.h"
#include "Physics/BoxShapePrototype.h"
#include "CSpeedWind.h"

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

// From src/Rendering/0x0052CD60_GraphicsStructures_SpeedTreeInstance_SetLod.cpp
// FUNCTION: 0x0052CD60
void GraphicsStructures::SpeedTreeInstance::SetLod(float lod)
{
    this->lod = lod;
    if (lod <= 0.0f)
    {
        drawBillboard = true;
        billboardFade = 1.0f;
        return;
    }
    CSpeedTreeRT::SLodValues s;
    model->GetLodValues(s, lod);
    kindAlpha[0] = s.kindAlpha0;
    kindAlpha[1] = s.kindAlpha1;
    branchLod = s.branchLod;
    int f = s.frondLod - 1;
    int zero = 0;
    frondLod = f < zero ? zero : f;
    if (s.leaf0 > -1)
    {
        leafLod[0] = s.leaf0;
        kindAlpha[2] = s.kindAlpha2;
    }
    else
    {
        leafLod[0] = -1;
    }
    if (s.leaf1 > -1)
    {
        leafLod[1] = s.leaf1;
        kindAlpha[3] = s.kindAlpha3;
    }
    else
    {
        leafLod[1] = -1;
    }
    float fade = s.fade;
    billboardFade = fade;
    bool on;
    if (fade > 0.0f)
    {
        on = true;
    }
    else
    {
        on = false;
    }
    drawBillboard = on;
}

// From
// src/Rendering/0x0052CE50_GraphicsStructures_SpeedTreeInstance_WriteBillboardLod.cpp
// FUNCTION: 0x0052CE50
void GraphicsStructures::SpeedTreeInstance::WriteBillboardLod(void *vertices)
{
    float *v = (float *)vertices;
    v[0x1C / 4] = billboardFade;
    v[0x6C / 4] = billboardFade;
    v[0xBC / 4] = billboardFade;
    v[0x10C / 4] = billboardFade;
}

// From
// src/Rendering/0x0052CE80_GraphicsStructures_SpeedTreeInstance_GetKindLod.cpp
// FUNCTION: 0x0052CE80
void GraphicsStructures::SpeedTreeInstance::GetKindLod(int kind, int *level, float *alpha, int slot)
{
    switch (kind)
    {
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

// From
// src/Rendering/0x0052CF20_GraphicsStructures_SpeedTreeInstance_IsActive.cpp
// FUNCTION: 0x0052CF20
bool GraphicsStructures::SpeedTreeInstance::IsActive()
{
    return unk8;
}

// From
// src/Rendering/0x0052CF30_GraphicsStructures_SpeedTreeInstance_IsVisible.cpp
// FUNCTION: 0x0052CF30
bool GraphicsStructures::SpeedTreeInstance::IsVisible()
{
    return visible;
}

// From
// src/Rendering/0x0052CF40_GraphicsStructures_SpeedTreeInstance_SetVisible.cpp
// FUNCTION: 0x0052CF40
void GraphicsStructures::SpeedTreeInstance::SetVisible(bool visible)
{
    if (visible)
    {
        flags |= 2;
        return;
    }
    flags &= 0xfffffffd;
}

// From
// src/Rendering/0x0052CF60_GraphicsStructures_SpeedTreeInstance_ReleasePhysics.cpp
// FUNCTION: 0x0052CF60
void GraphicsStructures::SpeedTreeInstance::ReleasePhysics()
{
    if (physicsObject != 0)
    {
        if (physicsActor != 0)
        {
            physicsObject->ReleaseActor(physicsActor);
            physicsActor = 0;
        }
        delete physicsObject;
        physicsObject = 0;
    }
    if (simulatableNode != 0)
    {
        delete simulatableNode;
        simulatableNode = 0;
    }
}

// From
// src/Rendering/0x0052E0D0_GraphicsStructures_SpeedTreeInstance_SpeedTreeInstance.cpp
// FUNCTION: 0x0052E0D0
GraphicsStructures::SpeedTreeInstance::~SpeedTreeInstance()
{
    ReleasePhysics();
    CSpeedWind *w = (CSpeedWind *)ownedBuffer;
    if (w != 0)
    {
        w->~CSpeedWind();
        operator delete(w);
        ownedBuffer = 0;
    }
}

// From
// src/Rendering/0x0052E150_GraphicsStructures_SpeedTreeInstance_FindSimulatableNodeByName.cpp
// FUNCTION: 0x0052E150
Physics::ISimulatableNode *GraphicsStructures::SpeedTreeInstance::FindSimulatableNodeByName(
    const ECBase::ECString *name)
{
    return simulatableNode;
}

// From
// src/Rendering/0x0052E160_GraphicsStructures_SpeedTreeInstance_GetBillboardParams.cpp
// FUNCTION: 0x0052E160
void GraphicsStructures::SpeedTreeInstance::GetBillboardParams(float *outPosition, float *outYaw, float *outScale,
                                                               float *outTint, int *drawDistance)
{
    *(__m128 *)outPosition = *(__m128 *)&position;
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

// From
// src/Rendering/0x0052E1D0_GraphicsStructures_SpeedTreeInstance_SetTint.cpp
// FUNCTION: 0x0052E1D0
void GraphicsStructures::SpeedTreeInstance::SetTint(const float *tint)
{
    Math::Vector4f v(tint[0], tint[1], tint[2], tint[3]);
    this->tint = v;
    this->tintFrond = v;
    this->tintLeaf = v;
}

// From
// src/Rendering/0x0052E350_GraphicsStructures_SpeedTreeInstance_DetachFromPhysicsScene.cpp
// FUNCTION: 0x0052E350
bool GraphicsStructures::SpeedTreeInstance::DetachFromPhysicsScene(void *scene)
{
    ReleasePhysics();
    return true;
}

// From
// src/Rendering/0x0052E360_GraphicsStructures_SpeedTreeInstance_UpdateBoundingSphere.cpp
// FUNCTION: 0x0052E360
void GraphicsStructures::SpeedTreeInstance::UpdateBoundingSphere()
{
    float box[6];
    ((CSpeedTreeRT *)model)->GetBoundingBox(box);
    Vector4f mn(box[0], box[1], box[2]);
    Vector4f mx(box[3], box[4], box[5]);
    Vector4f half = (mx - mn) * 0.5;
    _mm_store_ps(&sphereCenter.x, (position + (mn + half) * scale).v);
    Vector4f e = half * scale;
    size = FastSqrt(e.x * e.x + e.y * e.y + e.z * e.z);
}

// From
// src/Rendering/0x0052E490_GraphicsStructures_SpeedTreeInstance_UpdateYawVector.cpp
// FUNCTION: 0x0052E490
void GraphicsStructures::SpeedTreeInstance::UpdateYawVector()
{
    float angle = yaw;
    float zero = 0.0f;
    if (angle < zero)
    {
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

// the exe folds this trivial body with Stub::ReturnZero_4 (0x009BD510)
unsigned int GraphicsStructures::SpeedTreeInstance::GetPhysicsDescriptionNames(void *)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
Graphics::IAnimatable * GraphicsStructures::SpeedTreeInstance::GetAnimatable()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
unsigned int GraphicsStructures::SpeedTreeInstance::GetColumnCount()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
void * GraphicsStructures::SpeedTreeInstance::GetSimulatableUserData()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
unsigned int GraphicsStructures::SpeedTreeInstance::vf20()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::SpeedTreeInstance::AddGroupsMaskBits(unsigned int)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::SpeedTreeInstance::SetGroupsMask(unsigned int)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::SpeedTreeInstance::SetSimulatableUserData(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::SpeedTreeInstance::vf1C(unsigned int)
{}
