#include "gfx/GRefCount.h"
#include <stddef.h>
#include <new>
#include "GASGlobalContext.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009BFD20_FUN_009BFD20.cpp
struct CompareThing
{
    int value;
    bool operator!=(const CompareThing &other) const;
};
struct State_9BFD20
{
    void *unk0;
    void *unk4;
};
struct Unknown980BD0;
struct GASValue
{
    unsigned char type;
    CompareThing data;
    int unk08, unk0C;
    GASValue(int *param);
    GASValue(Unknown980BD0 *) throw();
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
void __fastcall FUN_00980BF0(State_9BFD20 *state);
// Compares the embedded GASValue with a converted value, then releases both
// temporaries.
// FUNCTION: 0x009BFD20
bool Owner::FUN_009BFD20()
{
    State_9BFD20 state;
    CompareThing *result = GASValue(&DAT_009BF730).FUN_00983020((GASValue *)&state, 0);
    bool changed = value.FUN_00980CF0(*result);
    FUN_00980BF0(&state);
    GASValue *temporary = (GASValue *)((char *)&state + 12);
    if (temporary->type >= 5)
        temporary->FUN_00983360();
    return changed;
}

// From src/ThirdParty_Scaleform/0x009BFD70_FUN_009BFD70.cpp
struct State
{
    int a, b, c;
};
struct FUN_00980C80_owner
{
    int a, b, c;
    void FUN_00980E50(const FUN_00980C80_owner &);
};
struct Movie
{
    char pad[0x1f4];
    int unk1F4;
    char pad1[0x9c];
    unsigned char unk294;
};
struct Context_9BFD70
{
    char pad[0x78];
    Movie *unk78;
};
struct Result
{
    char pad[0x9cc];
    unsigned char unk9CC;
};
Result *__fastcall FUN_00930D10(Context_9BFD70 *);
void __fastcall FUN_00980BF0(State *);
struct GASObject
{
    void SetMember(Context_9BFD70 *, int *, GASValue *, void *);
};
struct GASMouseCtorFunction : GASObject
{
    char pad[0x40];
    FUN_00980C80_owner unk40;
    void SetMember(Context_9BFD70 *, int *, GASValue *, void *);
};
// Updates the mouse state when the selected value matches, then forwards the
// call.
// FUNCTION: 0x009BFD70
void GASMouseCtorFunction::SetMember(Context_9BFD70 *context, int *value, GASValue *arg, void *fourth)
{
    if (*value == context->unk78->unk1F4 && context->unk78->unk294 == 1)
    {
        State state;
        unk40.FUN_00980E50(*(FUN_00980C80_owner *)arg->FUN_00983020((GASValue *)&state, (unsigned int)context));
        FUN_00980BF0(&state);
        bool result = ((Owner *)((char *)this - 0x10))->FUN_009BFD20();
        FUN_00930D10(context)->unk9CC = result;
    }
    GASObject::SetMember(context, value, arg, fourth);
}
