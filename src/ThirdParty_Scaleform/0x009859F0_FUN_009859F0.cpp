#include <windows.h>
namespace GMemory { void __stdcall Free(void*); }
struct RefCountedObject;
void __fastcall FUN_00948990(RefCountedObject*);
struct RefBlock { int unk0, unk4; LONG refs; };
struct Callback;
struct CallbackVtable { void* unk0; void (__fastcall *release)(Callback*, int); };
struct Callback { int unk0, unk4; CallbackVtable* vtable; };
struct GRefCountBaseImpl {
    char pad0[0x10]; RefCountedObject* unk10; Callback* unk14;
    char pad18[0x28]; RefBlock* unk40; RefBlock* unk44;
    ~GRefCountBaseImpl() throw();
    void FUN_009859F0();
};
// Releases reference-counted blocks and owned objects.
// FUNCTION: 0x009859F0
void GRefCountBaseImpl::FUN_009859F0() {
    RefBlock* p = unk44;
    if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) GMemory::Free(p);
    p = unk40;
    if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) GMemory::Free(p);
    Callback* callback = unk14;
    if (callback) callback->vtable->release(callback, 0);
    if (unk10) FUN_00948990(unk10);
    this->~GRefCountBaseImpl();
}

