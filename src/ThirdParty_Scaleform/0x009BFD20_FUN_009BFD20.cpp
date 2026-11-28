struct CompareThing
{
    int value;
    bool operator!=(const CompareThing &other) const;
};
struct State
{
    void *unk0;
    void *unk4;
};
struct GASValue
{
    unsigned char type;
    CompareThing data;
    int unk08, unk0C;
    GASValue(int *param);
    CompareThing *FUN_00983020(GASValue *dst, unsigned int flags);
    bool FUN_00980CF0(const CompareThing &other) const;
    void FUN_00983360();
};
struct Owner
{
    int pad[20];
    GASValue value;
    bool FUN_009BFD20();
};
extern int DAT_009BF730;
void __fastcall FUN_00980BF0(State *state);
// Compares the embedded GASValue with a converted value, then releases both
// temporaries.`r`n// FUNCTION: 0x009BFD20
bool Owner::FUN_009BFD20()
{
    State state;
    CompareThing *result = GASValue(&DAT_009BF730).FUN_00983020((GASValue *)&state, 0);
    bool changed = value.FUN_00980CF0(*result);
    FUN_00980BF0(&state);
    GASValue *temporary = (GASValue *)((char *)&state + 12);
    if (temporary->type >= 5)
        temporary->FUN_00983360();
    return changed;
}
