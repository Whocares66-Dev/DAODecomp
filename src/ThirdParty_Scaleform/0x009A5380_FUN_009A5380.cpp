#include "gfx/GMemory.h"
#include <new>
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
template <class T> class GRefCountBase
{
  public:
    virtual ~GRefCountBase() throw();
    int pad[3];
};
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
{
  public:
    GASObject(int) throw();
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
};
class GASBitmapData : public GASObject
{
  public:
    int pad[7];
    int unk30;
    GASBitmapData(int) throw();
    virtual ~GASBitmapData() throw();
    void FUN_009A4F00(int) throw();
};
struct Slot
{
    void *fn0;
    void(__fastcall *fn1)(void *, int);
};
struct Raw
{
    int a;
    int w4;
    Slot *w8;
};
struct Registry
{
    void FUN_00984200(Raw *obj);
};
struct Owner
{
    int unk0;
    Registry *unk4;
    int pad[4];
    int unk18;
};

// Creates a bitmap data object, registers it, then calls its slot 1 through
// field +8.
// FUNCTION: 0x009A5380
void FUN_009A5380(Owner *o)
{
    Raw *m = (Raw *)GMemory::Alloc(0x34);
    Raw *r;
    if (m)
    {
        m->w4 = 0x56471e89;
        m->w8 = (Slot *)0x9fe1234a;
        r = (Raw *)new (m) GASBitmapData(o->unk18);
    }
    else
    {
        r = 0;
    }
    o->unk4->FUN_00984200(r);
    if (r)
        r->w8->fn1(r, 0);
}
