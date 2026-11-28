#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
class Table
{
  public:
    void *unk0;
    void FUN_00924580(int);
};
void __fastcall FUN_00924F90(void *);
void __fastcall FUN_00926390(void *);
void __fastcall FUN_00980BF0(void *);

class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
    virtual void vf1();
    virtual void vf2();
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
    int unk18;
    int unk1C[3];
    void *unk28;
    int unk2C[2];
    int unk34[3];
    int unk40[3];
    Table *unk4C;
    virtual ~GASObject() throw()
    {
        void *p = unk28;
        if (p)
        {
            FUN_00926390(p);
            GMemory::Free(p);
        }
        FUN_00980BF0(unk1C);
        FUN_00924F90(&unk18);
    }
};
class GASBooleanObject;
template <class T, class U> class GASPrototype : public GASObject
{
  public:
    virtual ~GASPrototype() throw();
    virtual void vf1();
    virtual void vf2();
    virtual bool vf13(GASEnvironment *, char *, GASValue *);
    virtual void vf18();
    virtual void vf19();
};
// Destroys the prototype's stored tables and its base object.
// FUNCTION: 0x009B9750
template <> GASPrototype<GASBooleanObject, GASEnvironment>::~GASPrototype() throw()
{
    Table *p = unk4C;
    if (p)
    {
        p->FUN_00924580(0);
        if (p->unk0)
            GMemory::Free(p->unk0);
        GMemory::Free(p);
    }
    FUN_00980BF0(unk40);
    FUN_00980BF0(unk34);
}
