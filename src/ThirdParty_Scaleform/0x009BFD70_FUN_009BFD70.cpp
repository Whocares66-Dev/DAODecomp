struct State
{
    int a, b, c;
};
struct FUN_00980C80_owner
{
    int a, b, c;
    void FUN_00980E50(const FUN_00980C80_owner &);
};
struct GASValue
{
    GASValue *FUN_00983020(GASValue *, unsigned int);
};
struct Owner
{
    bool FUN_009BFD20();
};
struct Movie
{
    char pad[0x1f4];
    int unk1F4;
    char pad1[0x9c];
    unsigned char unk294;
};
struct Context
{
    char pad[0x78];
    Movie *unk78;
};
struct Result
{
    char pad[0x9cc];
    unsigned char unk9CC;
};
Result *__fastcall FUN_00930D10(Context *);
void __fastcall FUN_00980BF0(State *);
struct GASObject
{
    void vfunction5(Context *, int *, GASValue *, void *);
};
struct GASMouseCtorFunction : GASObject
{
    char pad[0x40];
    FUN_00980C80_owner unk40;
    void FUN_009BFD70(Context *, int *, GASValue *, void *);
};
// Updates the mouse state when the selected value matches, then forwards the
// call.
// FUNCTION: 0x009BFD70
void GASMouseCtorFunction::FUN_009BFD70(Context *context, int *value, GASValue *arg, void *fourth)
{
    if (*value == context->unk78->unk1F4 && context->unk78->unk294 == 1)
    {
        State state;
        unk40.FUN_00980E50(*(FUN_00980C80_owner *)arg->FUN_00983020((GASValue *)&state, (unsigned int)context));
        FUN_00980BF0(&state);
        bool result = ((Owner *)((char *)this - 0x10))->FUN_009BFD20();
        FUN_00930D10(context)->unk9CC = result;
    }
    GASObject::vfunction5(context, value, arg, fourth);
}
