namespace GMemory { void __stdcall Free(void*); }
struct Callback;
struct CallbackVtable { void* unk0; void (__fastcall *unk4)(Callback*, int); };
struct Callback { int unk0[2]; CallbackVtable* unk8; };
struct Array { void* unk0; void FUN_00986B80(int); };
struct Data { int unk0[3]; Callback* unkC; Array unk10; };
struct Owner { Data* unk0; Owner& FUN_0098B8D0(Owner&); };
// Transfers ownership, releasing the previously held data.
// FUNCTION: 0x0098B8D0
Owner& Owner::FUN_0098B8D0(Owner& other) {
    Data* p = unk0;
    if (p != other.unk0 && p) {
        p->unk10.FUN_00986B80(0);
        if (p->unk10.unk0) GMemory::Free(p->unk10.unk0);
        Callback* cb = p->unkC;
        if (cb) cb->unk8->unk4(cb, 0);
        GMemory::Free(p);
    }
    unk0 = other.unk0;
    other.unk0 = 0;
    return *this;
}

