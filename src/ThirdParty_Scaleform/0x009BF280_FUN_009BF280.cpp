#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)
#include "GASEnvironment.h"    // verified class header (tools/adopt.py)
// The interface header supplies a one-pointer view of the environment.
#define GASEnvironment GASObjectInterfaceEnvironmentView
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#undef GASEnvironment

struct Holder
{
    int unk0;
    void FUN_00924F90();
};
// This three-word state is distinct from GASEnvironment's embedded State.
struct ObjectState
{
    int unk0, unk4, unk8;
};
void __fastcall FUN_00980BF0(ObjectState *);
struct Table;
void __fastcall FUN_00926390(Table **);
struct GASObject : GRefCountBaseImpl, GASObjectInterface
{
    Holder unk18;
    ObjectState unk1C;
    Table **unk28;
    int unk2C;
    virtual ~GASObject() throw();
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
    virtual bool vf13(GASObjectInterfaceEnvironmentView *, char *, GASValue *);
    virtual void vf15();
};
inline GASObject::~GASObject() throw()
{
    Table **p = unk28;
    if (p)
    {
        FUN_00926390(p);
        GMemory::Free(p);
    }
    FUN_00980BF0(&unk1C);
    unk18.FUN_00924F90();
}
struct GASSelection : GASObject
{
};
struct ArrayData
{
    void *data;
    void FUN_00924580(unsigned);
};

template <class T, class E> struct GASPrototype : T
{
    ObjectState unk30, unk3C;
    ArrayData *unk48;
    virtual ~GASPrototype() throw();
    virtual bool vf13(GASObjectInterfaceEnvironmentView *, char *, GASValue *);
    virtual void vf18();
    virtual void vf19();
};
// Releases prototype state and destroys the object.
// FUNCTION: 0x009BF280
template <> GASPrototype<GASSelection, GASEnvironment>::~GASPrototype() throw()
{
    ArrayData *p = unk48;
    if (p)
    {
        p->FUN_00924580(0);
        if (p->data)
            GMemory::Free(p->data);
        GMemory::Free(p);
    }
    FUN_00980BF0(&unk3C);
    FUN_00980BF0(&unk30);
}
