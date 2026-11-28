#include <windows.h>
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
    int unk18, unk1C, unk20, unk24;
    void *unk28;
};
void __fastcall FUN_00926390(void *);
void __fastcall FUN_00924F90(void *);
void __fastcall FUN_00980BF0(void *);
inline GASObject::~GASObject() throw()
{
    void *ptr = unk28;
    if (ptr)
    {
        FUN_00926390(ptr);
        GMemory::Free(ptr);
    }
    FUN_00980BF0((char *)this + 0x1c);
    FUN_00924F90((char *)this + 0x18);
}
struct Ref
{
    int unk0, unk4;
    LONG count;
};
// Releases the reference at offset 0x38 and destroys the object.
// FUNCTION: 0x009B3230
void __fastcall FUN_009B3230(GASObject *object)
{
    Ref *ref = *(Ref **)((char *)object + 0x38);
    switch (InterlockedExchangeAdd(&ref->count, -1))
    {
    case 1:
        GMemory::Free(ref);
    }
    object->GASObject::~GASObject();
}
