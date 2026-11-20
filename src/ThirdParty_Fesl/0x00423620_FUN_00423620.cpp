#include <stdlib.h>
extern "C" int __cdecl printf(const char*, ...);
struct FeslAllocatorVtable { void* slots[7]; void* (__thiscall *allocate)(void*, unsigned, int); };
struct FeslAllocator { FeslAllocatorVtable* vtable; };
extern FeslAllocator* DAT_00c1d9e0;
extern void* PTR_FUN_00ae32a4;
struct FeslObject { void* volatile vtable; int unk04; int unk08, unk0C, unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C, unk30, unk34, unk38, unk3C, unk40, unk44; };
// Allocates and initializes a FESL object.
// FUNCTION: 0x00423620
FeslObject* FUN_00423620() {
    if (!DAT_00c1d9e0) printf("no FESL allocator defined\n");
    void* p;
    if (DAT_00c1d9e0) p = DAT_00c1d9e0->vtable->allocate(DAT_00c1d9e0, 0x48, 0);
    else p = malloc(0x48);
    if (p) {
        volatile FeslObject* obj = (FeslObject*)p;
        obj->vtable = &PTR_FUN_00ae32a4;
        obj->unk08 = 0;
        obj->unk0C = 0;
        obj->unk10 = 0;
        obj->unk14 = 0;
        obj->unk18 = 0;
        obj->unk1C = 0;
        obj->unk20 = 0;
        obj->unk24 = 0;
        obj->unk28 = 0;
        obj->unk2C = 0;
        obj->unk30 = 0;
        obj->unk34 = 0;
        obj->unk38 = 0;
        obj->unk3C = 0;
        obj->unk40 = 0;
        obj->unk44 = 0;
        obj->unk04 = 0;
        return (FeslObject*)obj;
    }
    return 0;
}


