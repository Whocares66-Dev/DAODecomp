namespace GMemory { void __stdcall Free(void*); }
struct State;
void __fastcall FUN_00980BF0(State*);
struct FUN_0097B320_t { int refs; void ReleasePair(); };
struct Entry { void* unk0; void* unk4; struct Ops* ops; };
struct Ops { void* unk0; void (__fastcall *release)(Entry*, int); };
struct FUN_00924320_t { void* data; void FUN_00924320(int); };
struct FUN_00927540_t { char pad0[8]; FUN_0097B320_t* unk8; Entry* unkC; char pad10[16]; State* unused; };
// Releases owned arrays, state, and references.
// FUNCTION: 0x00927540
void __fastcall FUN_00927540(FUN_00927540_t* self) {
    FUN_00924320_t* a = (FUN_00924320_t*)((char*)self + 0x30);
    a->FUN_00924320(0);
    if (a->data) GMemory::Free(a->data);
    FUN_00980BF0((State*)((char*)self + 0x20));
    Entry* entry = self->unkC;
    if (entry) entry->ops->release(entry, 0);
    FUN_0097B320_t* p = self->unk8;
    if (p && --p->refs <= 0) { p->ReleasePair(); GMemory::Free(p); }
}


