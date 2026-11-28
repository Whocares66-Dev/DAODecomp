#include "GASFnCall.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009CB4A0_FUN_009CB4A0.cpp
struct GFxASCharacter;
struct GFxCharacterHandle;
struct GASObject;
struct Interface
{
    void(__fastcall *add)(GASObject *);
    void(__fastcall *release)(GASObject *, int);
};
struct GASObject
{
    int unk0, unk4;
    Interface *ops;
};
struct GFxCharacterHandle
{
    int refs;
    ~GFxCharacterHandle();
};
struct GASStringNode
{
    int pad[3];
    int refs;
    void FUN_009802B0();
    __forceinline void Release()
    {
        if (--refs == 0)
            FUN_009802B0();
    }
};
struct GASString
{
    GASStringNode *node;
};
struct GFxASCharacter
{
    int unk0, unk4;
    struct Ops
    {
        void(__fastcall *add)(GFxASCharacter *);
        void(__fastcall *release)(GFxASCharacter *, int);
    } *ops;
    GFxCharacterHandle *FUN_0097DC20();
};
struct GASEnvironment;
struct GASValueEx : GASValue
{
    void FUN_00983360();
    int *FUN_00983980(GASString *, GASEnvironment *, int) const;
    GASObject *FUN_00983120(GASEnvironment *);
    GFxASCharacter *FUN_00982CA0(GASEnvironment *);
};
GASValueEx *__fastcall FUN_00983430(GASFnCall *, void *, unsigned);
struct FUN_0095B880_t
{
    void FUN_0095B880(const GASString &, GFxCharacterHandle *, GASObject *, const State &);
};
FUN_0095B880_t *__fastcall FUN_00930D10(GASEnvironment *);
void __fastcall FUN_00980BF0(State *);
// Inserts a value using three arguments and releases temporary references.
// FUNCTION: 0x009CB4A0
void FUN_009CB4A0(GASFnCall *context)
{
    GASValueEx *result = (GASValueEx *)context->unk04;
    result->FUN_00983360();
    result->type = 0;
    if (context->unk1C >= 3)
    {
        FUN_0095B880_t *table = FUN_00930D10((GASEnvironment *)context->unk18);
        GASString key;
        ((GASValueEx * (__thiscall *)(GASFnCall *, unsigned)) FUN_00983430)(context, 0)
            ->FUN_00983980(&key, (GASEnvironment *)context->unk18, -1);
        State value;
        ((GASValueEx * (__thiscall *)(GASFnCall *, unsigned)) FUN_00983430)(context, 2)
            ->FUN_00983020((GASValue *)&value, context->unk18);
        GFxCharacterHandle *ref = 0;
        GASObject *object = 0;
        if (((GASValueEx * (__thiscall *)(GASFnCall *, unsigned)) FUN_00983430)(context, 1)->type == 7)
        {
            GFxASCharacter *temp = ((GASValueEx * (__thiscall *)(GASFnCall *, unsigned)) FUN_00983430)(context, 1)
                                       ->FUN_00982CA0((GASEnvironment *)context->unk18);
            if (temp)
            {
                temp->ops->add(temp);
                GFxCharacterHandle *handle = temp->FUN_0097DC20();
                if (handle)
                    ++handle->refs;
                ref = handle;
                temp->ops->release(temp, 0);
            }
        }
        else
        {
            GASObject *resolved = ((GASValueEx * (__thiscall *)(GASFnCall *, unsigned)) FUN_00983430)(context, 1)
                                      ->FUN_00983120((GASEnvironment *)context->unk18);
            if (resolved)
                resolved->ops->add(resolved);
            object = resolved;
        }
        table->FUN_0095B880(key, ref, object, value);
        result = (GASValueEx *)context->unk04;
        result->FUN_00983360();
        result->type = 2;
        result->pad[3] = 1;
        if (object)
            object->ops->release(object, 0);
        if (ref && --ref->refs <= 0)
        {
            ref->~GFxCharacterHandle();
            GMemory::Free(ref);
        }
        FUN_00980BF0(&value);
        key.node->Release();
    }
}
