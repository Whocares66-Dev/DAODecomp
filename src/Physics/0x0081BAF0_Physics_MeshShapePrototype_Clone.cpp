#include <string.h>

void* __cdecl operator_new(unsigned int size);
void* __cdecl memcpy(void* dst, const void* src, unsigned int count);

namespace Physics {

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

class ShapePrototype {
public:
    virtual ~ShapePrototype();
    char pad0[0xe0 - 4];
    void CopyCommonFieldsTo(void* dest);
};

class MeshShapePrototype : public ShapePrototype {
public:
    MeshShapePrototype();
    virtual ~MeshShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* sizeOut, unsigned int* extraOut);
    MeshShapePrototype* Clone();
    int unkE0;
    int unkE4;
    int unkE8;
    int unkEC;
    int unkF0;
    void* unkF4;
    void* unkF8;
    MeshShapeData* unkFC;
    int unk100;
    float unk104;
    int unk108;
    unsigned char unk10C;
};

}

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
