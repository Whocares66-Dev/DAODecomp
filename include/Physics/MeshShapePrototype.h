#pragma once
#include "Physics/ShapePrototype.h"
#include <string.h>

namespace Physics
{
class MeshShapeData
{
  public:
    virtual void ScalarDelete(unsigned char flags);
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual MeshShapeData *Clone();
};
class MeshShapePrototype : public ShapePrototype
{
  public:
    MeshShapePrototype();
    virtual ~MeshShapePrototype();
    virtual void GetMemoryFootprint(int *sizeOut, int *extraOut);
    virtual MeshShapePrototype *Clone();
    void SetMesh(void *mesh);
    void SetMesh(const void *mesh);
    MeshShapeData *GetMesh();
    MeshShapePrototype *ScalarDelete(unsigned char flags);
    int unkE0, unkE4, unkE8, unkEC, unkF0;
    void *unkF4;
    void *unkF8;
    MeshShapeData *unkFC;
    int unk100;
    float unk104;
    int unk108;
    unsigned char unk10C;
};
} // namespace Physics
