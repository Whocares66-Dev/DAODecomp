struct Value {
    unsigned char type;
    char pad1[3];
    unsigned char boolean;
    void FUN_00983360();
    double FUN_00983A20(void*);
};
struct State {
    char pad0[4];
    Value* result;
    char pad8[0x10];
    void* unk18;
    int unk1C;
    Value* FUN_00983430(unsigned);
};

// Tests an argument for a non-finite value and writes a boolean result.
// FUNCTION: 0x00930870
void FUN_00930870(State* state) {
    int result = 1;
    if (state->unk1C >= 1) {
        double d = state->FUN_00983430(0)->FUN_00983A20(state->unk18);
        union { double d; unsigned __int64 bits; } u;
        u.d = d;
        if ((u.bits & 0x7ff0000000000000ui64) != 0x7ff0000000000000ui64 || (u.bits & 0xfffffffffffffui64) == 0)
            result = 0;
    }
    Value* out = state->result;
    out->FUN_00983360();
    out->boolean = result;
    out->type = 2;
}

