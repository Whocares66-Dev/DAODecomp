#include <intrin.h>
typedef struct {
    int unk0[6];
    void* unk18;
    int unk1C[12];
    void (__cdecl *unk4C)(void*);
} Entry;
typedef struct {
    int unk0[65];
    Entry* unk104;
    Entry* unk108;
} State;
// Calls each entry's callback and clears the active range.
// FUNCTION: 0x00428900
void __fastcall FUN_00428900(State* state) {
    Entry* end = state->unk108;
    for (Entry* p = state->unk104; p != end; ++p) {
        if (p->unk4C) {
            p->unk18 = &p->unk1C;
            p->unk4C(p);
        }
    }
    _ReadWriteBarrier();
    state->unk108 = state->unk104;
}
