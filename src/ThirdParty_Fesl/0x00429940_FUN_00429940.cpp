#include <intrin.h>
extern int DAT_00AE1790, DAT_00AE17E8, DAT_00AE1838, DAT_00AE1880, DAT_00AE1890, DAT_00AE18C0, DAT_00AE1944, DAT_00AE1948, DAT_00AE35FC, DAT_00AE5558;
struct FeslList { void* vftable; char pad4[0x10]; void* volatile unk14; char pad18[8]; void* volatile unk20; char pad24[8]; void FUN_0041F450(); };
void __fastcall FUN_0041F450(FeslList*);
struct Inner { void FUN_0041EFD0(); char pad4[0x18]; void* unk1C; };
struct Obj { void* vftable; void* unk4; char pad8[0x80]; void* unk88; char pad8C[0x118]; void* unk1A4; char pad1A8[0x1c]; void* unk1C4; char pad1C8[0x10]; FeslList list; Inner inner; void FUN_00429940(); };
// Resets embedded list state and object dispatch tables.
// FUNCTION: 0x00429940
void Obj::FUN_00429940() {
    Inner* p = &inner;
    inner.unk1C = &DAT_00AE18C0;
    p->FUN_0041EFD0();
    FeslList* l = &list;
    _ReadWriteBarrier();
    list.unk20 = &DAT_00AE1890;
    list.unk14 = &DAT_00AE1880;
    _ReadWriteBarrier();
    l->vftable = &DAT_00AE35FC;
    FUN_0041F450(l);
    l->vftable = &DAT_00AE1944;
    unk1C4 = &DAT_00AE5558;
    unk1A4 = &DAT_00AE1838;
    _ReadWriteBarrier();
    unk88 = &DAT_00AE17E8;
    unk4 = &DAT_00AE1790;
    vftable = &DAT_00AE1948;
}









