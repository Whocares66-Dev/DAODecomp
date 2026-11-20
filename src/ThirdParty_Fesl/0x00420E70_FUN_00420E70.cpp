#include <string.h>
struct Six { int a,b,c,d,e,f; };
struct Record { int unk0, unk4; int unk8[4]; Six unk18; Six unk30; unsigned unk48; };
struct State { int count; Record records[10]; };
// Pops a record and copies its data to the output.
// FUNCTION: 0x00420E70
bool __fastcall FUN_00420E70(State* state, void*, Record* out) {
    --state->count;
    if (state->count >= 0 && state->count < 10) {
        out->unk18 = state->records[state->count].unk18;
        out->unk0 = state->records[state->count].unk0;
        out->unk4 = state->records[state->count].unk4;
        out->unk30 = state->records[state->count].unk30;
        out->unk48 = state->records[state->count].unk48;
        memcpy(out->unk8, state->records[state->count].unk8, out->unk48);
        return true;
    }
    state->count = -1;
    return false;
}
