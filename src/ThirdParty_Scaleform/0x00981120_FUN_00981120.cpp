namespace GMemory { void __stdcall Free(void*); }
struct ScaleformTarget;
struct TargetVTable { void (__fastcall *first)(ScaleformTarget*); void (__fastcall *second)(ScaleformTarget*, int); };
struct ScaleformTarget { int unk0, unk4; TargetVTable* unk8; };
struct ScaleformOwner { int Method(ScaleformTarget*); };
struct Ref { int count; char unk4; };
// Releases a stale reference and processes the remaining target.
// FUNCTION: 0x00981120
int __fastcall FUN_00981120(void* p) {
    Ref*& ref = *(Ref**)((char*)p + 0x30);
    ScaleformTarget*& target = *(ScaleformTarget**)((char*)p + 0x34);

    if (target && !ref->unk4) {
        Ref* r = ref;
        if (r && --r->count == 0) GMemory::Free(r);
        ref = 0;
        target = 0;
    }
    ScaleformTarget* t = target;
    if (t) {
        t->unk8->first(t);
        t->unk8->first(t);
        t->unk8->second(t, 0);
        int result = (*(ScaleformOwner**)((char*)p + 0x38))->Method(t);
        t->unk8->second(t, 0);
        return result;
    }
    return 0;
}

