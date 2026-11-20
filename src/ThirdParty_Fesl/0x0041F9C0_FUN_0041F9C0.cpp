#include <intrin.h>
struct InterfaceVtable { void* slots[5]; void* (__thiscall *get)(void*); };
struct ResultVtable { void* slots[12]; unsigned (__thiscall *get)(void*); };
extern struct Interface { InterfaceVtable* vtable; } *DAT_00C1DA08;
struct Result { ResultVtable* vtable; };
// Returns a base size plus an offset, or rounds a requested size up to a multiple.
// FUNCTION: 0x0041F9C0
unsigned __stdcall FUN_0041F9C0(unsigned offset, unsigned size)
{
    unsigned n;
    if (!offset) {
        Result* p = (Result*)DAT_00C1DA08->vtable->get(DAT_00C1DA08);
        n = p->vtable->get(p);
        if (size > n) return (size / n + 1) * n;
    }
    if (offset) {
        Result* p = (Result*)DAT_00C1DA08->vtable->get(DAT_00C1DA08);
        offset += p->vtable->get(p);
        _ReadWriteBarrier();
        return offset;
    }
    return n;
}


