#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
struct State
{
    int pad[3];
};
void __fastcall FUN_00980BF0(State *);
void __fastcall FUN_00926390(void *);
struct Holder
{
    void FUN_00924F90();
    int unk0;
};
struct Table
{
    void *unk0;
    void FUN_00924580(int);
};

class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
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
    virtual void vf18();
    virtual void vf19();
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
class GASIme;
class GASEnvironment;
template <class T, class E> class GASPrototype : public GASObject
{
  public:
    State unk30;
    State unk3C;
    Table *unk48;
    virtual bool vf13(GASEnvironment *, char *, GASValue *);
    virtual void vf18();
    virtual void vf19();
    virtual ~GASPrototype() throw();
};
// Releases prototype tables and inherited object resources.
// FUNCTION: 0x009CB070
template <> GASPrototype<GASIme, GASEnvironment>::~GASPrototype() throw()
{
    Table *p = unk48;
    if (p)
    {
        p->FUN_00924580(0);
        if (p->unk0)
            GMemory::Free(p->unk0);
        GMemory::Free(p);
    }
    FUN_00980BF0(&unk3C);
    FUN_00980BF0(&unk30);
}
