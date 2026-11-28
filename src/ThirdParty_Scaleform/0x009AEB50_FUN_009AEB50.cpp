#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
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
    virtual bool vf13(GASEnvironment *, char *, GASValue *);
    virtual void vf15();
    int pad18[4];
    void *unk28;
};
void __fastcall FUN_00926390(void *);
void __fastcall FUN_00924F90(void *);
struct State;
void __fastcall FUN_00980BF0(State *);
void __fastcall FUN_009AEAE0(void *);
inline GASObject::~GASObject() throw()
{
    void *ptr = unk28;
    if (ptr)
    {
        FUN_00926390(ptr);
        GMemory::Free(ptr);
    }
    FUN_00980BF0((State *)((char *)this + 0x1c));
    FUN_00924F90((char *)this + 0x18);
}
// Destroys state at offset 0x30, then the GASObject base.
// FUNCTION: 0x009AEB50
void __fastcall FUN_009AEB50(GASObject *object)
{
    FUN_009AEAE0((char *)object + 0x30);
    object->GASObject::~GASObject();
}
