#include "Stub.h"
typedef struct
{
    int FUN_00437650(unsigned);
} FeslResult;
typedef struct
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual FeslResult *f3c();
} FeslManager;
extern FeslManager *DAT_00C1D9E4;
typedef struct
{
    char pad[0x48];
    int unk48;
    int unk4C;
    void FUN_00441FE0();
    void FUN_00442090(Stub *, int);
} FeslObject;
// Updates state and resolves the value provided by the input object.
// FUNCTION: 0x00442090
void FeslObject::FUN_00442090(Stub *p, int unused)
{
    if (!p->IsDwordSet_0x20())
    {
        FUN_00441FE0();
        return;
    }
    unk48 = 5;
    unsigned v = p->GetDword_0x20();
    FeslResult *result = DAT_00C1D9E4->f3c();
    unk4C = result->FUN_00437650(v);
}
