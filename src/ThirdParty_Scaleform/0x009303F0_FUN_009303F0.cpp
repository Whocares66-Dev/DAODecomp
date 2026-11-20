struct State {
    int unk0; State* unk4; int pad8[4]; int unk18;
    State* FUN_00983430(unsigned);
    double FUN_00983A20(int);
    void FUN_00983360();
};
// Selects the greater of two numeric arguments and writes it to the result.
// FUNCTION: 0x009303F0
void FUN_009303F0(State* state) {
    double a = state->FUN_00983430(0)->FUN_00983A20(state->unk18);
    double b = state->FUN_00983430(1)->FUN_00983A20(state->unk18);
    double result = a > b ? a : b;
    State* out = state->unk4;
    if ((unsigned char)out->unk0 >= 5) out->FUN_00983360();
    *(char*)out = 3;
    *(double*)((char*)out + 4) = result;
}
