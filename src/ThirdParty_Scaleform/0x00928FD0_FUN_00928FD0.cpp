#include <windows.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct Data { unsigned length, capacity; volatile long refs; };
struct Object { Data* data; Object* FUN_0090F2A0(const char*); };
struct Callback;
struct CallbackVtable { void (__fastcall *add)(Callback*); void (__fastcall *release)(Callback*, int); };
struct Callback { int unk0, unk4; CallbackVtable* unk8; };
struct Pair { Object* first; Callback** second; };
struct Table { int unk0; void FUN_00928730(Pair*); };
struct Owner { char pad0[0xf0]; Table* unkF0; void FUN_00928FD0(const char*, Callback*); };
// Associates a string with a reference-counted callback.
// FUNCTION: 0x00928FD0
void Owner::FUN_00928FD0(const char* name, Callback* callback) {
    if (!unkF0) {
        Table* p = (Table*)GMemory::Alloc(4);
        if (p) p->unk0 = 0;
        else p = 0;
        unkF0 = p;
    }
    Callback* saved = callback;
    if (saved) { _ReadWriteBarrier(); saved->unk8->add(saved); }
    Callback* local = saved;
    Object* str = (Object*)&callback;
    str->FUN_0090F2A0(name);
    Pair pair = { str, &local };
    unkF0->FUN_00928730(&pair);
    Data* data = str->data;
    if (InterlockedExchangeAdd(&data->refs, -1) - 1 == 0) GMemory::Free(data);
    if (local) local->unk8->release(local, 0);
}

