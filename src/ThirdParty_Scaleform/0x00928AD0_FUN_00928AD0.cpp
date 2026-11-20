namespace GMemory { void __stdcall Free(void*); }
struct GUnknown;
struct GUnknownVtable { void* unk0; void (__fastcall *unk4)(GUnknown*, int); };
struct GUnknown { int unk0; int unk4; GUnknownVtable* unk8; };
struct GArray { void* unk0; void FUN_00925040(int); };
struct GRecord { GUnknown* unk0; GArray unk4; };
// Releases the array, referenced object, and allocation when present.
// FUNCTION: 0x00928AD0
void FUN_00928AD0(GRecord* p)
{
    if (p) {
        p->unk4.FUN_00925040(0);
        if (p->unk4.unk0) GMemory::Free(p->unk4.unk0);
        if (p->unk0) p->unk0->unk8->unk4(p->unk0, 0);
        GMemory::Free(p);
    }
}
