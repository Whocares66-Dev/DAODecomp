#pragma once
// OC3Ent::Face::FxObject: FaceFX's root object: a vftable of four slots (scalar
// deleting destructor at slot 2, 0x00A12AF0), no data of its own.
// FxUseAllocator routes every FaceFX object through FaceFX's allocator: the
// scalar deleting destructors free with the object's size (FxObject 0x00A12AF0:
// push 4; push esi; call FxFree 0x00A085C0; FxAnimSet 0x00A0B780: push 0x20;
// FxActor 0x00A0B4A0: push 0x60A4), and the class constructors allocate with
// FxAlloc 0x00A08AC0 (FxActor 0x00A0B3A0: push 0x60A4; call FxAlloc).
#include <new>
#include <stddef.h>

namespace OC3Ent
{
namespace Face
{
class FxArchive;
class FxClass;
char *__cdecl FxAlloc(unsigned int);       // 0x00A08AC0
void __cdecl FxFree(unsigned char *, unsigned int); // 0x00A085C0
class FxUseAllocator
{
  public:
    static void *operator new(size_t numBytes)
    {
        return FxAlloc(numBytes);
    }
    static void *operator new(size_t, void *where)
    {
        return where;
    }
    static void operator delete(unsigned char *p, size_t numBytes)
    {
        FxFree(p, numBytes);
    }
    static void operator delete(void *, void *)
    {
    }
};
class FxObject : public FxUseAllocator
{
  public:
    FxObject();                             // 0x00A12A00
    static FxClass *ConstructClassDesc();   // 0x00A12A70
    virtual FxClass *vf00();                // 0x00A12B20
    virtual void vf04();                    // 0x00A12B40
    virtual inline ~FxObject();             // body 0x00A12A10, deleting 0x00A12AF0
    virtual void Serialize(FxArchive &arc); // 0x00A12A20
};
} // namespace Face
} // namespace OC3Ent
