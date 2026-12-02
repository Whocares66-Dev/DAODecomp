#include <string.h>
#include "GASEnvironment.h" // verified class header (tools/adopt.py)

struct GASString;
struct Weak;
struct Movie;
struct Arg;
struct Node;
struct TextRef;
struct RefThingCtor;
struct Context_9BE260;
struct RefObj
{
    int a, b, c, refs;
    void FUN_009802B0();
};
struct GASValue
{
    union {
        int word;
        unsigned char type;
    };
    union {
        RefObj *value;
        unsigned char bvalue;
    };
    int unk8, unkC;
    void FUN_00983360();
    unsigned char FUN_00982F20(int);
    RefObj **FUN_00983980(RefObj **, void *, int);
    int *FUN_00983980(int *, GASEnvironment *, int) const;
    GASValue *FUN_00983020(GASValue *, unsigned int);
    void FUN_00980E50(GASValue *);
};
struct GASObject
{
    char pad0[0x24];
    union {
        Value **elements;
        Weak *weak;
    };
    union {
        int count;
        Movie *movie;
    };
    bool SetMember(GASEnvironment *, const GASString &, const Value &, void *);
    bool SetMember(GASEnvironment *, RefObj **, GASValue *, int);
    bool SetMember(Context_9BE260 *, TextRef *, RefThingCtor *, int);
    void SetMemberRaw(void *, void *, GASValue *, void *);
    bool SetMemberRaw(Arg *, Node **, int, int);
};
struct GASStageCtorFunction : GASObject
{
    bool vfunction13(Arg *, Node **, int, int);
    bool SetMember(GASEnvironment *, RefObj **, GASValue *, int);
};
struct GASFnCall
{
    int pad[6];
    int unk18;
    bool CheckThisPtr(int);
    void ThisPtrError(const char *, int, int);
};

// From src/ThirdParty_Scaleform/0x009B6C50_FUN_009B6C50.cpp
void *__stdcall FUN_00419220(unsigned int);
double __fastcall FUN_00983A20(const Value *, void *, int);
struct ArrayElementValue : Value
{
    ArrayElementValue()
    {
        type = 0;
    }
    void *operator new(unsigned int size)
    {
        return FUN_00419220(size);
    }
};

struct GASStringNode
{
    const char *text;
    void *manager;
    GASStringNode *lower;
};
struct GASString
{
    GASStringNode *node;
};
struct GASContext
{
    char pad0[0x238];
    GASString length;
};
void __fastcall FUN_009808A0(int *);
void __fastcall FUN_00983480(Value *, void *, const Value *);
int FUN_009B5DE0(char ***);

struct Object
{
    void FUN_009B67F0(int);
};

struct GASArrayObject : GASObject
{
    bool SetMember(GASEnvironment *, const GASString &, const Value &, void *);
};

__forceinline bool assignArrayProperty(GASEnvironment *env, const GASString &name, const Value &value,
                                       GASArrayObject *array, void *flags)
{
    const GASString &length =
        (*reinterpret_cast<GASContext *const *>(reinterpret_cast<const char *>(env) + 0x78))->length;
    bool equal;
    if (*reinterpret_cast<const unsigned char *>(reinterpret_cast<const char *>(env) + 0x7c) > 6)
    {
        equal = length.node == name.node;
    }
    else
    {
        if (!name.node->lower)
            FUN_009808A0((int *)name.node);
        equal = length.node->lower == name.node->lower;
    }

    if (equal)
    {
        int n = (int)reinterpret_cast<double(__thiscall *)(const Value *, int)>(&FUN_00983A20)(&value, 0);
        ((Object *)((char *)array - 0x10))->FUN_009B67F0(n < 0 ? 0 : n);
        return array->GASObject::SetMember(env, name, value, flags);
    }

    int index = FUN_009B5DE0((char ***)&name);
    if (index >= 0)
    {
        if (index >= array->count)
            ((Object *)((char *)array - 0x10))->FUN_009B67F0(index + 1);
        if (!array->elements[index])
        {
            Value *p = new ArrayElementValue;
            array->elements[index] = p;
        }
        // The copy consumes ecx and one stack argument. Its fastcall stand-in
        // ignores edx.
        typedef void(__thiscall * CopyValueFn)(Value *, const Value *);
        reinterpret_cast<CopyValueFn>(&FUN_00983480)(array->elements[index], &value);
        return true;
    }
    return array->GASObject::SetMember(env, name, value, flags);
}

// Assigns the array length or an indexed element and forwards other property
// writes.
// FUNCTION: 0x009B6C50
bool GASArrayObject::SetMember(GASEnvironment *env, const GASString &name, const Value &value, void *flags)
{
    return assignArrayProperty(env, name, value, this, flags);
}

// From src/ThirdParty_Scaleform/0x009B91C0_FUN_009B91C0.cpp
struct Args_9B91C0
{
    int unk0;
    GASValue *result;
    char *object;
    int unkC[3];
    void *context;
};
typedef GASValue *(__thiscall *VirtualFn)(void *, GASValue *);
__forceinline void Release(RefObj *p)
{
    --p->refs;
    if (p->refs == 0)
        p->FUN_009802B0();
}
// Converts a Boolean receiver into a string value.
// FUNCTION: 0x009B91C0
void FUN_009B91C0(Args_9B91C0 *args)
{
    if (!((GASFnCall *)args)->CheckThisPtr(10))
    {
        ((GASFnCall *)args)->ThisPtrError("Boolean", 0, 0);
        return;
    }
    void *object = args->object ? args->object - 16 : 0;
    GASValue temp;
    RefObj *ref;
    RefObj **value = (*(VirtualFn **)object)[2](object, &temp)->FUN_00983980(&ref, args->context, -1);
    GASValue *result = args->result;
    if ((unsigned char)result->type >= 5)
        result->FUN_00983360();
    *(unsigned char *)&result->type = 5;
    result->value = *value;
    ++result->value->refs;
    Release(ref);
    if ((unsigned char)temp.type >= 5)
        temp.FUN_00983360();
}

// From src/ThirdParty_Scaleform/0x009B9270_FUN_009B9270.cpp
bool __fastcall FUN_00982E20(void *, void *, int);
struct Args_9B9270
{
    int unk0;
    GASValue *result;
    char *object;
    int pad[3];
    int context;
};
typedef GASValue *(__thiscall *GetValue)(void *, GASValue *);
// Converts the wrapped Boolean value and stores it in the result.
// FUNCTION: 0x009B9270
void FUN_009B9270(Args_9B9270 *args)
{
    if (!((bool(__thiscall *)(void *, int))FUN_00982E20)(args, 10))
    {
        ((GASFnCall *)args)->ThisPtrError("Boolean", 0, 0);
        return;
    }
    GASValue temp;
    void *object = args->object ? args->object - 16 : 0;
    unsigned char b = (*(GetValue **)object)[2](object, &temp)->FUN_00982F20(args->context);
    GASValue *result = args->result;
    result->FUN_00983360();
    result->bvalue = b;
    result->type = 2;
    if (temp.type >= 5)
        temp.FUN_00983360();
}

// From src/ThirdParty_Scaleform/0x009BC470_FUN_009BC470.cpp
struct State;
void __fastcall FUN_00980BF0(State *);
// Copies a value and invokes the object operation with a temporary value.
// FUNCTION: 0x009BC470
bool __fastcall FUN_009BC470(char *self, void *, int **arg, GASValue *value)
{
    GASValue temp;
    ((GASValue *)(self + 0x40))->FUN_00980E50(value->FUN_00983020(&temp, 0));
    FUN_00980BF0((State *)&temp);
    *(unsigned char *)&value = 3;
    *(unsigned char *)&temp.type = 10;
    ((GASObject *)(self + 0x10))->SetMemberRaw(arg, (char *)*arg + 0x124, &temp, &value);
    if (*(unsigned char *)&temp.type >= 5)
        temp.FUN_00983360();
    return true;
}
