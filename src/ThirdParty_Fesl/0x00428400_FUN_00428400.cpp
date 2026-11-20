#include <stdlib.h>
extern "C" int __cdecl printf(const char*, ...);
typedef struct { void* unk0[7]; void* (__thiscall *allocate)(void*, unsigned, int); } AllocatorVtable;
typedef struct { AllocatorVtable* vtable; } Allocator;
extern Allocator* DAT_00C1D9E0;
typedef struct { void* FUN_00427EC0(int); } Object;
// Allocates and initializes a 0x17c-byte object.
// FUNCTION: 0x00428400
void* FUN_00428400(int arg) {
    if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
    void* p;
    if (DAT_00C1D9E0) p = DAT_00C1D9E0->vtable->allocate(DAT_00C1D9E0, 0x17c, 0);
    else p = malloc(0x17c);
    if (p) return ((Object*)p)->FUN_00427EC0(arg);
    return 0;
}


