#include <new>
template <class T> class __declspec(novtable) GFxLogBase;
#include "GASFnCall.h" // verified class header (tools/adopt.py)

// Storage stays with the caller if construction throws. VC8 otherwise emits
// an unwind handler for the standard placement delete.
namespace
{
enum InPlace
{
    inPlace
};
} // namespace
__forceinline void *operator new(size_t, void *storage, InPlace) throw()
{
    return storage;
}

struct Value
{
    unsigned char type;
    int a, b, c;
    void FUN_00983360();
    Value *FUN_00982A50(const Value *);
};
struct Stack
{
    Value *current;
    Value *begin;
    Value *end;
    int unk0C;
    int unk10;
    int page;
    void FUN_00925520();
    void FUN_00926290();
};
struct GFxHolder
{
    virtual void f0();
    virtual bool f1();
    int unk04;
    Stack state;
};

inline GASFnCall::~GASFnCall()
{
    unk0C.FUN_00980BF0();
}
struct Wrapper
{
    int value;
    void FUN_00980CD0(GASFnCall *, int);
};
struct Property
{
    char pad[28];
    Wrapper setter;
};
struct Object
{
    unsigned char type;
    char pad[3];
    Property *property;
    void FUN_00984C40(GFxHolder *, int, Value *);
};
void __cdecl FUN_009333D0(GFxHolder *, const char *, ...);
// Invokes a property setter with one value, or logs a missing setter.
// FUNCTION: 0x00984C40
void Object::FUN_00984C40(GFxHolder *holder, int arg, Value *value)
{
    if (type == 9)
    {
        if (holder)
        {
            if (property->setter.value)
            {
                Stack *state = &holder->state;
                state->current++;
                Value result;
                result.type = 0;
                if (state->current >= state->end)
                    state->FUN_00925520();
                if (state->current)
                    state->current->FUN_00982A50(value);
                struct Storage
                {
                    int a, b, c, d, e, f, g, h, i;
                } storage;
                GASFnCall *call = (GASFnCall *)&storage;
                int index = (state->current - state->begin) + state->page * 32 - 32;
                property->setter.FUN_00980CD0(::new (call, inPlace) GASFnCall((int)&result, arg, (int)holder, 1, index),
                                              0);
                call->GASFnCall::~GASFnCall();
                if (state->current->type >= 5)
                    state->current->FUN_00983360();
                state->current--;
                if (state->current < state->begin)
                    state->FUN_00926290();
                if (result.type >= 5)
                    result.FUN_00983360();
            }
            else if (holder->f1())
                FUN_009333D0(holder, "Error: setter method is null.");
        }
    }
}
