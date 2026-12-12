// The original translation unit of the object 0x005B5CC0..0x005B5E70 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodeUsePoint.h"
#include "GraphicsStructures/ObjectNodeBone.h"

// From
// src/Rendering/0x005B5CC0_GraphicsStructures_ObjectNodeUsePoint_GetMemoryFootprint.cpp
// FUNCTION: 0x005B5CC0
void GraphicsStructures::ObjectNodeUsePoint::GetMemoryFootprint(int *size, int *shared)
{
    int baseFirst;
    int baseSecond;
    *size = 0;
    *shared = 0;
    *size += sizeof(ObjectNodeUsePoint);
    ObjectNode::GetMemoryFootprint(&baseFirst, &baseSecond);
    *size += baseFirst;
    *shared += baseSecond;
}

// From
// src/Rendering/0x005B5D00_GraphicsStructures_ObjectNodeBone_GetMemoryFootprint.cpp
// FUNCTION: 0x005B5D00
void GraphicsStructures::ObjectNodeBone::GetMemoryFootprint(int *size, int *shared)
{
    int baseFirst;
    int baseSecond;
    *size = 0;
    *shared = 0;
    *size += sizeof(ObjectNodeBone);
    ObjectNode::GetMemoryFootprint(&baseFirst, &baseSecond);
    *size += baseFirst;
    *shared += baseSecond;
}

// From
// src/Rendering/0x005B5D40_GraphicsStructures_ObjectNodeBone_UpdateWorldTransform.cpp
// FUNCTION: 0x005B5D40
void GraphicsStructures::ObjectNodeBone::UpdateWorldTransform(Math::Matrix4x4f *a, Math::Matrix4x4f *b, Math::Matrix4x4f *c)
{
    ObjectNode::UpdateWorldTransform(a, b, c);
    Math::Matrix4x4f tmp;
    skinMatrix = *Math::Matrix4x4f::Multiply(&tmp, &modelSpaceMatrix, &bindInverse);
}

// From
// src/Rendering/0x005B5DB0_GraphicsStructures_ObjectNodeBone_UpdateBindPose.cpp
// FUNCTION: 0x005B5DB0
void GraphicsStructures::ObjectNodeBone::UpdateBindPose(Math::Matrix4x4f *parentBind)
{
    Math::Matrix4x4f localBind;
    Math::Matrix4x4f worldBind;
    Math::Matrix4x4f inv;
    Math::Matrix4x4f::FromQuaternionTranslation(localBind.m, &localRotation.x, &restTranslation.x);
    Math::Matrix4x4f::Multiply(&worldBind, parentBind, &localBind);
    bindInverse = *worldBind.InverseRigid(&inv);
    ObjectNode **p;
    ObjectNode **e;
    children.GetRange(&p, &e);
    while (p != e)
    {
        (*p)->UpdateBindPose(&worldBind);
        ++p;
    }
}

// the exe folds this trivial body with bytes b811000000c3 (0x009A79F0)
int GraphicsStructures::ObjectNodeBone::GetKind()
{
    return 17;
}
