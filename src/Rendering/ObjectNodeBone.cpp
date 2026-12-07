// The original translation unit of the object 0x005B5CC0..0x005B5E70 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodeUsePoint.h"
#include "GraphicsStructures/ObjectNodeBone.h"
#include <new>
namespace Math { class Matrix4x4f; }

// From
// src/Rendering/0x005B5CC0_GraphicsStructures_ObjectNodeUsePoint_GetMemoryFootprint.cpp
// FUNCTION: 0x005B5CC0
void GraphicsStructures::ObjectNodeUsePoint::GetMemoryFootprint(int *size, int *shared)
{
    int baseFirst;
    int baseSecond;
    int *puVar1 = size;
    int *puVar2 = shared;
    *puVar1 = 0;
    *puVar2 = 0;
    *puVar1 += 0x180;
    ObjectNode::GetMemoryFootprint(&baseFirst, &baseSecond);
    *puVar1 += baseFirst;
    *puVar2 += baseSecond;
}

// From
// src/Rendering/0x005B5D00_GraphicsStructures_ObjectNodeBone_GetMemoryFootprint.cpp
// FUNCTION: 0x005B5D00
void GraphicsStructures::ObjectNodeBone::GetMemoryFootprint(int *size, int *shared)
{
    int baseFirst;
    int baseSecond;
    int *s = size;
    int *h = shared;
    *s = 0;
    *h = 0;
    *s += 0x200;
    ObjectNode::GetMemoryFootprint(&baseFirst, &baseSecond);
    *s += baseFirst;
    *h += baseSecond;
}

// From
// src/Rendering/0x005B5D40_GraphicsStructures_ObjectNodeBone_UpdateWorldTransform.cpp
// FUNCTION: 0x005B5D40
void GraphicsStructures::ObjectNodeBone::UpdateWorldTransform(Math::Matrix4x4f *a, Math::Matrix4x4f *b, Math::Matrix4x4f *c)
{
    ObjectNode::UpdateWorldTransform(a, b, c);
    Math::Matrix4x4f tmp;
    skinMatrix = *Math::Matrix4x4f::Multiply(&tmp, &this->modelSpaceMatrix, &this->bindInverse);
}

// From
// src/Rendering/0x005B5DB0_GraphicsStructures_ObjectNodeBone_UpdateBindPose.cpp
// FUNCTION: 0x005B5DB0
void GraphicsStructures::ObjectNodeBone::UpdateBindPose(void *parentBind)
{
    Math::Matrix4x4f local90;
    Math::Matrix4x4f local50;
    Math::Matrix4x4f inv;
    Math::Matrix4x4f::FromQuaternionTranslation(local90.m, (float *)&localRotation, (float *)&restTranslation);
    Math::Matrix4x4f::Multiply(&local50, (Math::Matrix4x4f *)parentBind, &local90);
    Math::Matrix4x4f *r = (Math::Matrix4x4f *)local50.InverseRigid(inv.m);
    *(__m128 *)&bindInverse.m[0] = *(__m128 *)&r->m[0];
    *(__m128 *)&bindInverse.m[4] = *(__m128 *)&r->m[4];
    *(__m128 *)&bindInverse.m[8] = *(__m128 *)&r->m[8];
    *(__m128 *)&bindInverse.m[12] = *(__m128 *)&r->m[12];
    ObjectNode **p;
    ObjectNode **e;
    children.GetRange(&p, &e);
    while (p != e)
    {
        (*p)->UpdateBindPose(&local50);
        ++p;
    }
}

// the exe folds this trivial body with bytes b811000000c3 (0x009A79F0)
int GraphicsStructures::ObjectNodeBone::GetKind()
{
    return 17;
}
