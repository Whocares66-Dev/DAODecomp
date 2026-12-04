// The original translation unit of the object 0x0057B820..0x0057BD40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/ObjectNodeCrust.h"
#include "GraphicsStructures/ObjectNodeCrustBlueprint.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/Dependency.h"
#include "Math/Matrix4x4f.h"
#include "Quaternion.h"
#include "Math/Vector3f.h"
#include <xmmintrin.h>
#include <math.h>

class AttachDependency
{
  public:
    virtual ~AttachDependency()
    {
    }
};

namespace GraphicsStructures
{
class AttachDependency
{
  public:
    virtual ~AttachDependency();
};

} // namespace GraphicsStructures

// From
// src/Rendering/0x0057B820_GraphicsStructures_ObjectNodeCrust_ObjectNodeCrust.cpp

static __forceinline float TwiceDiffTimes(float a, float b, float c)
{
    return (a - b) * 2.0 * c;
}

__forceinline void *operator new(unsigned int, Math::Vector4f *storage)
{
    return storage;
}

struct __declspec(align(16)) QuatCrossVec
{
    float x, y, z, w;
};

static __forceinline float RotationDot(const Quaternion &a, const Quaternion &b)
{
    const double ax = a.x;
    const double bw = b.w;
    return ax * b.x + a.y * b.y + a.z * b.z + a.w * bw;
}

static __forceinline void BlendRotations(Quaternion *out, const Quaternion *a, const Quaternion *b, float fromWeight,
                                         float toWeight)
{
    const double aX = fromWeight * a->x;
    const double bX = b->x * toWeight;
    out->x = bX + aX;
    out->y = fromWeight * a->y + toWeight * b->y;

    const double bZ = toWeight * b->z;
    out->z = a->z * fromWeight + bZ;

    const float &aW = a->w;
    const double bW = toWeight * b->w;
    out->w = bW + fromWeight * aW;
}

// FUNCTION: 0x0057B820
GraphicsStructures::ObjectNodeCrust::ObjectNodeCrust(Object *owner, ObjectNodeBlueprint *blueprint)
    : ObjectNode(owner, blueprint)
{
    unk184 = 0;
    hookId = static_cast<ObjectNodeCrustBlueprint *>(blueprint)->GetHookID();
}

// From
// src/Rendering/0x0057B8B0_GraphicsStructures_ObjectNodeCrust_ObjectNodeCrust.cpp
// FUNCTION: 0x0057B8B0
GraphicsStructures::ObjectNodeCrust::~ObjectNodeCrust()
{
    if (attachDependency)
        delete attachDependency;
}

// From
// src/Rendering/0x0057B930_GraphicsStructures_ObjectNodeCrust_GetHookID.cpp
// FUNCTION: 0x0057B930
int GraphicsStructures::ObjectNodeCrust::GetHookID()
{
    return hookId;
}

// From
// src/Rendering/0x0057B940_GraphicsStructures_ObjectNodeCrust_SetAttachDependency.cpp
// FUNCTION: 0x0057B940
void GraphicsStructures::ObjectNodeCrust::SetAttachDependency(void *dependency)
{
    unk184 = dependency;
}

// From
// src/Rendering/0x0057B950_GraphicsStructures_ObjectNodeCrust_GetAttachDependency.cpp
// FUNCTION: 0x0057B950
int GraphicsStructures::ObjectNodeCrust::GetAttachDependency()
{
    return (int)unk184;
}

// From
// src/Rendering/0x0057B960_GraphicsStructures_ObjectNodeCrust_ClearAttachDependency.cpp
// FUNCTION: 0x0057B960
void GraphicsStructures::ObjectNodeCrust::ClearAttachDependency()
{
    unk184 = 0;
}

// From
// src/Rendering/0x0057B970_GraphicsStructures_ObjectNodeCrust_DeleteAttachDependency.cpp
// FUNCTION: 0x0057B970
void GraphicsStructures::ObjectNodeCrust::DeleteAttachDependency()
{
    if (attachDependency)
    {
        delete attachDependency;
        attachDependency = 0;
    }
}

// From
// src/Rendering/0x0057B9A0_GraphicsStructures_ObjectNodeCrust_GetMemoryFootprint.cpp
// FUNCTION: 0x0057B9A0
void GraphicsStructures::ObjectNodeCrust::GetMemoryFootprint(int *a, int *b)
{
    int *pa = a;
    int *pb = b;
    *pa = 0;
    *pb = 0;
    *pa += 0x190;
    ObjectNode::GetMemoryFootprint((int *)&a, (int *)&b);
    *pa += (int)a;
    *pb += (int)b;
}

// From
// src/Rendering/0x0057BA30_GraphicsStructures_ObjectNodeCrust_UpdateWorldTransform.cpp
// FUNCTION: 0x0057BA30
void GraphicsStructures::ObjectNodeCrust::UpdateWorldTransform(void *a, void *b, void *c)
{
    if (attachDependency != 0)
    {
        reinterpret_cast<Dependency *>(attachDependency)->Update();
        float s = owner->GetScale();
        Math::Vector4f scale;
        scale.x = s;
        scale.y = s;
        scale.z = s;
        unsigned int count = children.size();
        for (unsigned int i = 0; i < count; ++i)
        {
            Math::Matrix4x4f inv;
            Math::Matrix4x4f tmp;
            children[i]->UpdateWorldTransform(
                &worldMatrix, &objectWorldMatrix,
                Math::Matrix4x4f::Multiply(
                    &tmp, &modelSpaceMatrix,
                    reinterpret_cast<Math::Matrix4x4f *>(worldMatrix.InverseScaled(inv.Floats(), &scale.x))));
        }
    }
    else
    {
        ObjectNode::UpdateWorldTransform(a, b, c);
    }
}

// From src/Core/0x0057BB50_Quaternion_RotateTwoVectors.cpp
// FUNCTION: 0x0057BB50
void Quaternion::RotateTwoVectors(const Vector3 &in0, const Vector3 &in1, Vector3 &out0, Vector3 &out1)
{
    float xx = x * x;
    float yy = y * y;
    float zz = z * z;
    float yx = y * x;
    float zx = z * x;
    float wx = w * x;
    float zy = z * y;
    float wy = w * y;
    float zw = z * w;
    __declspec(align(16)) Vector3 a, b;
    __declspec(align(16)) Vector3 r0(1.0 - (yy + zz) * 2.0, (yx - zw) * 2.0, (wy + zx) * 2.0);
    __declspec(align(16)) Vector3 r1;
    r1.SetX((zw + yx) * 2.0);
    r1.y = 1.0 - (xx + zz) * 2.0;
    r1.z = (zy - wx) * 2.0;
    __declspec(align(16)) Vector3 r2((zx - wy) * 2.0, (wx + zy) * 2.0, 1.0 - (yy + xx) * 2.0);

    a.x = in0.x;
    a.SetYZ(in0.y, in0.z);
    b.x = in1.x;
    b.SetYZ(in1.y, in1.z);

    out0.x = r0.y * a.y + r0.x * a.x + r0.z * a.z;
    const double yProduct0 = static_cast<double>(a.y) * r1.y;
    out0.y = yProduct0 + r1.x * a.x + r1.z * a.z;
    out0.z = r2.y * a.y + r2.x * a.x + r2.z * a.z;
    out1.x = r0.y * b.y + r0.x * b.x + r0.z * b.z;
    const double yProduct1 = static_cast<double>(b.y) * r1.y;
    out1.y = yProduct1 + r1.x * b.x + r1.z * b.z;
    out1.z = r2.y * b.y + r2.x * b.x + r2.z * b.z;
}

// Overrides with the same code as a sibling class's (the linker folded each pair).
namespace GraphicsStructures
{
using namespace Graphics;
void *GraphicsStructures::ObjectNodeCrust::GetName()
{
    return ObjectNode::GetName();
}

// folded in the exe with GASTextFieldObject::GetKind (0x008CED90)
int ObjectNodeCrust::GetKind() const
{
    return 13;
}

} // namespace GraphicsStructures
