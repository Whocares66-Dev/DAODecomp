#include "../../include/Physics/MeshShapePrototype.h"

namespace Physics {
__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};
}

namespace ECMemory {
void operator_delete(void* p);
}

void* __cdecl operator_new(unsigned int size);

void* __cdecl memcpy(void* dst, const void* src, unsigned int count);

void __cdecl operator delete(void*);

// From src/Physics/0x0081B280_Physics_MeshShapePrototype_SetMesh.cpp
// FUNCTION: 0x0081B280
void Physics::MeshShapePrototype::SetMesh(void* mesh)
{
    if (unkFC != 0) {
        unkFC->ScalarDelete(1);
        unkFC = (MeshShapeData*)mesh;
        return;
    }
    unkFC = (MeshShapeData*)mesh;
}

// From src/Physics/0x0081B2C0_Physics_MeshShapePrototype_GetMesh.cpp
// FUNCTION: 0x0081B2C0
Physics::MeshShapeData* Physics::MeshShapePrototype::GetMesh()
{
    return unkFC;
}

// From src/Physics/0x0081B2E0_Physics_MeshShapePrototype_GetMemoryFootprint.cpp
// FUNCTION: 0x0081B2E0
void Physics::MeshShapePrototype::GetMemoryFootprint(unsigned int* sizeOut, unsigned int* extraOut)
{
    *sizeOut = 0;
    *extraOut = 0;
    *sizeOut += 0x110;
    *sizeOut = unkE8 * unkE0 + *sizeOut;
    *sizeOut = *sizeOut + unkEC * unkE4 * 3;
}

// From src/Physics/0x0081B560_Physics_MeshShapePrototype_MeshShapePrototype.cpp
// FUNCTION: 0x0081B560
Physics::MeshShapePrototype::MeshShapePrototype()
    : ShapePrototype(5, Vec4(0.0f, 0.0f, 0.0f, 1.0f), Vec4(0.0f, 0.0f, 0.0f, 1.0f))
{
    unkE0 = 0;
    unk104 = 0.0f;
    unkE4 = 0;
    unkE8 = 0;
    unkEC = 0;
    unkF0 = 0;
    unkF4 = 0;
    unkF8 = 0;
    unkFC = 0;
    unk100 = 0;
    unk108 = 0;
    unk10C = 0;
}

// From src/Physics/0x0081B690_Physics_MeshShapePrototype_MeshShapePrototype.cpp
// FUNCTION: 0x0081B690
Physics::MeshShapePrototype::~MeshShapePrototype()
{
    ECMemory::operator_delete((void*)unkF4);
    void* q = (void*)unkF8;
    ECMemory::operator_delete(q);
    if (unkFC) {
        void** vt = *(void***)unkFC;
        ((void (__thiscall*)(void*, int))vt[0])(unkFC, 1);
    }
}

// From src/Physics/0x0081BAF0_Physics_MeshShapePrototype_Clone.cpp
// FUNCTION: 0x0081BAF0
Physics::MeshShapePrototype* Physics::MeshShapePrototype::Clone()
{
    MeshShapePrototype* p = new MeshShapePrototype();
    CopyCommonFieldsTo(p);
    p->unkE0 = unkE0;
    p->unkE4 = unkE4;
    p->unkE8 = unkE8;
    p->unkEC = unkEC;
    p->unkF0 = unkF0;
    p->unk100 = unk100;
    p->unk104 = unk104;
    p->unk108 = unk108;
    p->unk10C = unk10C;
    if (unkFC != 0) {
        p->unkFC = unkFC->Clone();
    }
    if ((unsigned)unkE8 > 0 && (unsigned)unkE0 > 0) {
        p->unkF4 = operator_new(unkE8 * unkE0);
        memcpy(p->unkF4, unkF4, unkE8 * unkE0);
    }
    if ((unsigned)unkEC > 0 && (unsigned)unkE4 > 0) {
        p->unkF8 = operator_new(unkEC * unkE4 * 3);
        memcpy(p->unkF8, unkF8, unkE4 * unkEC * 3);
    }
    return p;
}

// From src/Physics/0x0081BDE0_Physics_MeshShapePrototype_scalardeletingdestructor.cpp
namespace Physics {
// FUNCTION: 0x0081BDE0
MeshShapePrototype* MeshShapePrototype::ScalarDelete(unsigned char flags)
{
    this->MeshShapePrototype::~MeshShapePrototype();
    if (flags & 1)
        operator delete(this);
    return this;
}
}

