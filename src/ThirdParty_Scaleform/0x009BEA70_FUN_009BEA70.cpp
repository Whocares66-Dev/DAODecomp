#include <string.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct Item;
struct ItemOps
{
    void(__thiscall *first)(Item *);
    void(__fastcall *second)(Item *, int);
};
struct Item
{
    int unk0, unk4;
    ItemOps *unk8;
};
struct Result
{
    Item *unk0;
    int unk4;
    float unk8, unkC, unk10, unk14;
    short unk18;
    char unk1A, unk1B;
};
struct GASEnvironment;
struct ScaleformTarget
{
    Item **FUN_009AE9F0(Item **);
    void FUN_009533A0(Result *);
    void FUN_00952810(Result *);
    void FUN_00952940(short, int, bool *, Result *);
};

struct GASEnvironment;
struct TextRef;
struct GASValue
{
    unsigned char type;
    void FUN_00983360();
    Item *FUN_00982CA0(GASEnvironment *);
    void FUN_00983EA0(Item *);
    TextRef *FUN_00983980(TextRef *, GASEnvironment *, int) const;
};
struct RefObj
{
    const char *unk0;
    int unk4, unk8, unkC;
    void FUN_009802B0();
    __forceinline int *Decrement()
    {
        --unkC;
        _ReadWriteBarrier();
        return &unkC;
    }
};
struct TextRef
{
    RefObj *value;
    bool FUN_0091F920(const char *);
};
__declspec(noinline) bool TextRef::FUN_0091F920(const char *other)
{
    return strcmp(value->unk0, other) == 0;
}
ScaleformTarget *__fastcall FUN_00930D10(GASEnvironment *);
struct State
{
    int unk0;
    GASValue *value;
    int pad[4];
    GASEnvironment *env;
    int count;
    GASValue *FUN_00983430(unsigned);
};
// Processes a directional or tab navigation request.
// FUNCTION: 0x009BEA70
void FUN_009BEA70(State *state)
{
    GASValue *value = state->value;
    int temporary = 0;
    struct
    {
        Item *temp;
        ScaleformTarget *volatile target;
    } locals;
    locals.target = 0;
    value->FUN_00983360();
    value->type = 0;
    if (state->count)
    {
        ScaleformTarget *got = FUN_00930D10(state->env);
        locals.target = got;
        Item *volatile saved;
        Item *raw;
        if (state->count >= 2)
        {
            raw = state->FUN_00983430(1)->FUN_00982CA0(state->env);
            saved = raw;
            _ReadWriteBarrier();
        }
        else
        {
            temporary |= 1;
            Item **result = got->FUN_009AE9F0(&locals.temp);
            saved = *result;
            raw = const_cast<Item *&>(saved);
        }
        if (raw)
            raw->unk8->first(raw);
        if ((temporary & 1) && locals.temp)
            locals.temp->unk8->second(locals.temp, 0);
        TextRef text;
        state->FUN_00983430(0)->FUN_00983980(&text, state->env, -1);
        RefObj *p = text.value;
        bool shift = false;
        short key;
        if (!strcmp(p->unk0, "up"))
            key = 0x26;
        else if (!strcmp(p->unk0, "down"))
            key = 0x28;
        else if (text.FUN_0091F920("left"))
            key = 0x25;
        else if (text.FUN_0091F920("right"))
            key = 0x27;
        else if (text.FUN_0091F920("tab"))
            key = 9;
        else if (text.FUN_0091F920("shifttab"))
        {
            shift = true;
            key = 9;
        }
        else
        {
            p = text.value;
            if (--p->unkC == 0)
                p->FUN_009802B0();
            Item *item = saved;
            if (item)
                item->unk8->second(item, 0);
            return;
        }
        Item *item = const_cast<Item *&>(saved);
        ScaleformTarget *target = locals.target;
        Result result;
        result.unk0 = 0;
        result.unk18 = 0;
        result.unk1B = 0;
        target->FUN_00952810(&result);
        if (item)
            item->unk8->first(item);
        if (result.unk0)
            result.unk0->unk8->second(result.unk0, 0);
        result.unk0 = item;
        result.unk1A = 1;
        target->FUN_00952940(key, 5, &shift, &result);
        target->FUN_009533A0(&result);
        state->value->FUN_00983EA0(result.unk0);
        if (result.unk0)
            result.unk0->unk8->second(result.unk0, 0);
        p = text.value;
        if (--p->unkC == 0)
            p->FUN_009802B0();
        if (item)
            item->unk8->second(item, 0);
    }
}
