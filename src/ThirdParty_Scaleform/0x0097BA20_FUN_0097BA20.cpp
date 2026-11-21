struct RefObj { int unk0[3]; int unkC; unsigned unk10; void FUN_009802B0(); };
struct Handle { RefObj* value; Handle(const Handle&); };
struct Wrapper { RefObj* object; Handle FUN_00980B30(); };
struct ScaleformStringRef { RefObj* node; unsigned GetLengthCached(); };
struct Object { int FUN_0097FD20(int); };
struct RefCounted;
struct RefHolder { void Assign(RefCounted**); };
__forceinline void Release(RefObj* p) { if (--p->unkC == 0) p->FUN_009802B0(); }
// Tests a string flag or its underscore-prefixed handle flag.
// FUNCTION: 0x0097BA20
bool FUN_0097BA20(ScaleformStringRef* str, RefHolder* out) {
    if ((unsigned char)(str->node->unk10 >> 29) & 1) return true;
    if (str->GetLengthCached() > 0 && ((Object*)str)->FUN_0097FD20(0) == 95) {
        Handle h = ((Wrapper*)str)->FUN_00980B30();

        if ((unsigned char)(h.value->unk10 >> 28) & 1) {
            if (out) out->Assign((RefCounted**)&h.value);

            Release(h.value);
            return true;
        }
        Release(h.value);
    }
    return false;
}



