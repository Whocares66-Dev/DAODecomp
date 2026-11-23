#pragma once
#include "Graphics/IMemoryFootprint.h"
#include <string.h>

namespace Physics {
struct Vec4;
class MeshShapeData {
public:
    virtual void ScalarDelete(unsigned char flags);
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual MeshShapeData* Clone();
};
class ShapePrototype : public Graphics::IMemoryFootprint {
public:
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(int*, int*);
    virtual ShapePrototype* Clone();
    ShapePrototype(int kind, const Vec4& a, const Vec4& b);
    void CopyCommonFieldsTo(void* dest);
    char pad0[0xe0 - 4];
};
class MeshShapePrototype : public ShapePrototype {
public:
    MeshShapePrototype();
    virtual ~MeshShapePrototype();
    virtual void GetMemoryFootprint(int* sizeOut, int* extraOut);
    virtual MeshShapePrototype* Clone();
    void SetMesh(void* mesh);
    MeshShapeData* GetMesh();
    MeshShapePrototype* ScalarDelete(unsigned char flags);
    int unkE0, unkE4, unkE8, unkEC, unkF0;
    void* unkF4;
    void* unkF8;
    MeshShapeData* unkFC;
    int unk100;
    float unk104;
    int unk108;
    unsigned char unk10C;
};
}
