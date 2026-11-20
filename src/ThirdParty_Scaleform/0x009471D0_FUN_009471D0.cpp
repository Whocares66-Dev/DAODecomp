struct Object { virtual ~Object(); };
struct Array { int first, last; Object** FUN_00946E50(int); };
struct State { int pad[5]; int unk14; int unk18; Array unk1C; };
// Releases the objects in the indexed range and resets the limit.
// FUNCTION: 0x009471D0
void __fastcall FUN_009471D0(State* state) {
    int i = state->unk1C.first;
    Array* array = &state->unk1C;
    for (; i <= state->unk1C.last; ++i) {
        Object* p = *array->FUN_00946E50(i);
        if (p) delete p;
        *array->FUN_00946E50(i) = 0;
    }
    state->unk14 = 0x7fffffff;
}
