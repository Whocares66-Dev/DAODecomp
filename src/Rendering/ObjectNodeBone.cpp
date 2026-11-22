#include "../../include/GraphicsStructures/ObjectNodeBone.h"

__forceinline void* operator new(unsigned int, void* p) { return p; }

__forceinline void operator delete(void*, void*) {}

// From src/Rendering/0x005B0920_GraphicsStructures_ObjectNodeBone_ObjectNodeBone.cpp
// FUNCTION: 0x005B0920
void* GraphicsStructures::ObjectNodeBone::ConstructAt(void* where, void* owner, void* blueprint)
{
    GraphicsStructures::ObjectNodeBone* p = new (where) GraphicsStructures::ObjectNodeBone(owner, blueprint);
    return p;
}

// From src/Rendering/0x005B5D00_GraphicsStructures_ObjectNodeBone_GetMemoryFootprint.cpp
// FUNCTION: 0x005B5D00
void GraphicsStructures::ObjectNodeBone::GetMemoryFootprint(unsigned int* size, unsigned int* shared)
{
    unsigned int* s = size;
    unsigned int* h = shared;
    *s = 0;
    *h = 0;
    *s += 0x200;
    ObjectNode::GetMemoryFootprint((unsigned int*)&size, (unsigned int*)&shared);
    *s += (unsigned int)size;
    *h += (unsigned int)shared;
}

// From src/Rendering/0x005B5D40_GraphicsStructures_ObjectNodeBone_UpdateWorldTransform.cpp
// FUNCTION: 0x005B5D40
void GraphicsStructures::ObjectNodeBone::UpdateWorldTransform(int a, int b, int c)
{
    ObjectNode::UpdateWorldTransform(a, b, c);
    Math::Matrix4x4f tmp;
    Math::Matrix4x4f* p = Math::Matrix4x4f::Multiply(&tmp, &this->modelSpaceMatrix, &this->unk180);
    _mm_store_ps(&this->unk1C0.m00, _mm_load_ps(&p->m00));
    _mm_store_ps(&this->unk1C0.m10, _mm_load_ps(&p->m10));
    _mm_store_ps(&this->unk1C0.m20, _mm_load_ps(&p->m20));
    _mm_store_ps(&this->unk1C0.m30, _mm_load_ps(&p->m30));
}

// From src/Rendering/0x005B5DB0_GraphicsStructures_ObjectNodeBone_UpdateBindPose.cpp
// FUNCTION: 0x005B5DB0
void GraphicsStructures::ObjectNodeBone::UpdateBindPose(void* parentBind)
{
    Math::Matrix4x4f local90;
    Math::Matrix4x4f local50;
    Math::Matrix4x4f inv;
    Math::Matrix4x4f::FromQuaternionTranslation(&local90, &localRotation, &restTranslation);
    Math::Matrix4x4f::Multiply(&local50, (Math::Matrix4x4f*)parentBind, &local90);
    Math::Matrix4x4f* r = local50.InverseRigid(&inv);
    *(__m128*)&bindInverse.m[0] = *(__m128*)&r->m[0];
    *(__m128*)&bindInverse.m[4] = *(__m128*)&r->m[4];
    *(__m128*)&bindInverse.m[8] = *(__m128*)&r->m[8];
    *(__m128*)&bindInverse.m[12] = *(__m128*)&r->m[12];
    void* begin;
    void* end;
    children.GetVectorRange(&begin, &end);
    ObjectNode** p = (ObjectNode**)begin;
    ObjectNode** e = (ObjectNode**)end;
    while (p != e) {
        (*p)->UpdateBindPose(&local50);
        ++p;
    }
}





