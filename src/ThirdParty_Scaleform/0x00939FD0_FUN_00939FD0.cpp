#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
struct GASRef;
struct GASRefVTable
{
    void *unk0;
    void(__fastcall *release)(GASRef *, int);
};
struct GASRef
{
    int unk0, unk4;
    GASRefVTable *unk8;
};
struct Holder
{
    int unk0;
    void FUN_00924F90();
};
struct State
{
    int unk0, unk4, unk8;
};
void __fastcall FUN_00980BF0(State *);
void __fastcall FUN_00926390(void *);

struct GASObject : GRefCountBaseImpl, GASObjectInterface
{
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual bool vf13(GASEnvironment *, char *, GASValue *);
    virtual void vf15();
    Holder unk18;
    State unk1C;
    void *unk28;
    int unk2C;
    virtual ~GASObject() throw()
    {
        void *p = unk28;
        if (p)
        {
            FUN_00926390(p);
            GMemory::Free(p);
        }
        FUN_00980BF0(&unk1C);
        unk18.FUN_00924F90();
    }
};
template <class T> struct GArrayDataBase
{
    int data[3];
    void Clear();
};
struct GArray
{
    void *data;
    int unk4, unk8;
    void FUN_00924580(int);
};
struct GASSuperObject : GASObject
{
    GArray unk30;
    GArrayDataBase<int> unk3C;
    int unk48, unk4C, unk50;
    int *unk54;
    int unk58;
    GASRef *unk5C;
};
// Releases references and array storage before destroying the object.
// FUNCTION: 0x00939FD0
void __fastcall FUN_00939FD0(GASSuperObject *p)
{
    if (p->unk5C)
        p->unk5C->unk8->release(p->unk5C, 0);
    int *ref = p->unk54;
    if (ref && --*ref == 0)
        GMemory::Free(ref);
    p->unk3C.Clear();
    p->unk30.FUN_00924580(0);
    if (p->unk30.data)
        GMemory::Free(p->unk30.data);
    p->GASObject::~GASObject();
}
