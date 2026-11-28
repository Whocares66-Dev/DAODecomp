struct Value
{
    double FUN_00983A20(char *);
};
struct Context
{
    void FUN_0094E750(int);
};
struct State
{
    char pad[0x18];
    char *unk18;
    int unk1C;
    Value *FUN_00983430(unsigned);
};
Context *__fastcall FUN_00930D10(char *);
// Applies an integer argument to the object obtained from the state.
// FUNCTION: 0x009CBE00
void FUN_009CBE00(State *state)
{
    if (state->unk1C >= 1)
    {
        Context *obj = FUN_00930D10(state->unk18);
        double value = state->FUN_00983430(0)->FUN_00983A20(state->unk18);
        union {
            double d;
            unsigned __int64 u;
        } bits;
        bits.d = value;
        if ((bits.u & 0x7ff0000000000000ui64) != 0x7ff0000000000000ui64 || (bits.u & 0x000fffffffffffffui64) == 0)
            obj->FUN_0094E750((int)value);
    }
}
