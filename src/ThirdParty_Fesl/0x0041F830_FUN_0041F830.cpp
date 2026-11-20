typedef struct { void (__thiscall *destroy)(void*, int); } *VTable0;
typedef struct { void* unk0; void* unk4; void (__thiscall *destroy)(void*, int); } *VTable2;
typedef struct { VTable0 vtable; } *Object0;
typedef struct { VTable2 vtable; } *Object2;
extern struct { char pad0[0x70]; Object2 unk70; char pad74[0x44]; Object0 unkB8; } *DAT_00C1D9E4;
// Releases the two objects held by the global Fesl state.
// FUNCTION: 0x0041F830
void FUN_0041F830() {
    Object0* a = &DAT_00C1D9E4->unkB8;
    if (*a) (*a)->vtable->destroy(*a, 1);
    *a = 0;
    Object2* b = &DAT_00C1D9E4->unk70;
    if (*b) (*b)->vtable->destroy(*b, 1);
    *b = 0;
}
