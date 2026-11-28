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
    bool FUN_009BDC20(GASEnvironment *, RefObj **, GASValue *, int);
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
    bool FUN_009B6C50(GASEnvironment *, const GASString &, const Value &, void *);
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
bool GASArrayObject::FUN_009B6C50(GASEnvironment *env, const GASString &name, const Value &value, void *flags)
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

// From src/ThirdParty_Scaleform/0x009BD320_FUN_009BD320.cpp
struct Node
{
    int unk0, unk4, unk8;
};
struct Context
{
    char pad[0x1cc];
    Node *unk1CC;
    Node *unk1D0;
};
struct Arg
{
    Context *context;
    unsigned char unk4;
};
// Checks two stage names before forwarding to the base object.
// FUNCTION: 0x009BD320
bool GASStageCtorFunction::vfunction13(Arg *a, Node **b, int c, int d)
{
    Node **p = &a->context->unk1CC;
    bool equal;
    if (a->unk4 > 6)
        equal = *p == *b;
    else
    {
        if ((*b)->unk8 == 0)
            FUN_009808A0((int *)*b);
        equal = (*p)->unk8 == (*b)->unk8;
    }
    if (!equal)
    {
        Node **q = &a->context->unk1D0;
        if (a->unk4 > 6)
            equal = *q == *b;
        else
        {
            if ((*b)->unk8 == 0)
                FUN_009808A0((int *)*b);
            equal = (*q)->unk8 == (*b)->unk8;
        }
        if (!equal)
            return GASObject::SetMemberRaw(a, b, c, d);
    }
    return true;
}

// From src/ThirdParty_Scaleform/0x009BDC20_FUN_009BDC20.cpp
struct ContextOwner
{
    bool FUN_0092A6D0(RefObj **, const char *);
    bool FUN_009BD2B0(Node **, const char *);
};
struct ScaleformStringRef
{
    unsigned FUN_0097FCF0();
    int FUN_0097FD20(int);
};
struct Holder
{
    void FUN_00980750(RefObj **);
};
struct Receiver
{
    void FUN_009BDA30(GASEnvironment *);
};
struct Secondary
{
    void(__fastcall *add)(void *);
    void(__fastcall *release)(void *, int);
};
struct Movie
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void SetScale(int);
    virtual int GetScale();
    virtual void SetAlign(int);
    int pad;
    Secondary *secondary;
};
struct Weak
{
    int refs;
    char dead;
};
static __forceinline int ParseAlign(ScaleformStringRef *s)
{
    int b = 0;
    unsigned n = s->FUN_0097FCF0();
    if (n >= 1)
    {
        int a = s->FUN_0097FD20(0);
        if (n >= 2)
            b = s->FUN_0097FD20(1);
        if (a == 'T')
        {
            if (b == 'L')
                goto topLeft;
            if (b == 'R')
                goto topRight;
            return 1;
        }
        if (a == 'L' && b == 'T')
        {
        topLeft:
            return 5;
        }
        if (a == 'R' && b == 'T')
        {
        topRight:
            return 6;
        }
        if (a == 'B')
        {
            if (b == 'L')
                goto bottomLeft;
            if (b == 'R')
                goto bottomRight;
            return 2;
        }
        if (a == 'L' && b == 'B')
        {
        bottomLeft:
            return 7;
        }
        if (a == 'R' && b == 'B')
        {
        bottomRight:
            return 8;
        }
        if (a == 'L')
            return 3;
        if (a == 'R')
            return 4;
        return 0;
    }
    else
        return 0;
}
// Sets stage scale mode or alignment, otherwise delegates to the base object.
// FUNCTION: 0x009BDC20
bool GASStageCtorFunction::FUN_009BDC20(GASEnvironment *env, RefObj **name, GASValue *value, int flags)
{
    if (movie && !weak->dead)
    {
        Weak *w = weak;
        if (w && --w->refs == 0)
            GMemory::Free(w);
        weak = 0;
        movie = 0;
    }
    Movie *m = movie;
    if (m)
    {
        m->secondary->add(m);
        m->secondary->add(m);
        m->secondary->release(m, 0);
    }
    ContextOwner *context = (ContextOwner *)&env->unk78;
    if (context->FUN_0092A6D0(name, "scaleMode"))
    {
        value->FUN_00983980((int *)&value, env, -1);
        int old = m->GetScale();
        int mode;
        if (context->FUN_009BD2B0((Node **)&value, "noScale"))
            mode = 0;
        else if (context->FUN_009BD2B0((Node **)&value, "exactFit"))
            mode = 2;
        else
            mode = context->FUN_009BD2B0((Node **)&value, "noBorder") ? 3 : 1;
        m->SetScale(mode);
        if (old != mode && mode == 0)
            ((Receiver *)((char *)this - 16))->FUN_009BDA30(env);
        RefObj *r = (RefObj *)value;
        if (--r->refs == 0)
            r->FUN_009802B0();
        m->secondary->release(m, 0);
        return true;
    }
    else if (context->FUN_0092A6D0(name, "align"))
    {
        int temp;
        ((Holder *)value->FUN_00983980(&temp, env, -1))->FUN_00980750((RefObj **)&value);
        RefObj *r = (RefObj *)temp;
        if (--r->refs == 0)
            r->FUN_009802B0();
        m->SetAlign(ParseAlign((ScaleformStringRef *)&value));
    }
    else
    {
        bool result = GASObject::SetMember(env, name, value, flags);
        if (m)
            m->secondary->release(m, 0);
        return result;
    }
    RefObj *r = (RefObj *)value;
    if (--r->refs == 0)
        r->FUN_009802B0();
    m->secondary->release(m, 0);
    return true;
}

// From src/ThirdParty_Scaleform/0x009BE260_FUN_009BE260.cpp
struct Input
{
    virtual int f00();
    virtual int f04();
    virtual int f08();
    virtual int f0c();
    virtual int f10();
    virtual int f14();
    virtual int f18();
    virtual int f1c();
    virtual int f20();
    virtual int f24();
    virtual int f28();
    virtual int f2c();
    virtual int f30();
    virtual int f34();
    virtual int f38();
    virtual int f3c();
    virtual int f40();
    virtual int f44();
    virtual int f48();
    virtual int f4c();
    virtual int f50();
    virtual int f54();
    virtual int f58();
    virtual int f5c();
    virtual int f60();
    virtual int f64();
    virtual int f68();
    virtual int f6c();
    virtual int f70();
    virtual int f74();
    virtual int f78();
    virtual int f7c();
    virtual int f80();
    virtual int f84();
    virtual int f88();
    virtual int f8c();
    virtual int f90();
    virtual int f94();
};
struct Object_9BE260
{
    char pad[0xae4];
    unsigned char unkAE4, unkAE5, unkAE6, unkAE7;
    void FUN_00950D30(Input *);
};
struct TextRef
{
    char **text;
    bool FUN_0091F920(const char *);
};
struct RefThingCtor
{
    bool FUN_00982F20(char *);
    Input *FUN_00982CA0(char *);
};
struct Context_9BE260
{
    char pad[0x78];
    struct State_9BE260 *state;
};
struct State_9BE260
{
    char pad[0x294];
    char unk294;
};
Object_9BE260 *__fastcall FUN_00930D10(char *);
struct GASSelectionCtorFunction : GASObject
{
    bool vfunction5(Context_9BE260 *, TextRef *, RefThingCtor *, int);
};
// Sets selection focus properties or delegates to the base object.
// FUNCTION: 0x009BE260
bool GASSelectionCtorFunction::vfunction5(Context_9BE260 *context, TextRef *name, RefThingCtor *value, int flags)
{
    if (context->state->unk294 == 1)
    {
        Object_9BE260 *object = FUN_00930D10((char *)context);
        if (!strcmp(*name->text, "disableFocusAutoRelease"))
        {
            object->unkAE4 = value->FUN_00982F20((char *)context) ? 1 : 2;
            return true;
        }
        if (!strcmp(*name->text, "alwaysEnableArrowKeys"))
        {
            object->unkAE5 = value->FUN_00982F20((char *)context) ? 1 : 2;
            return true;
        }
        if (name->FUN_0091F920("disableFocusRolloverEvent"))
        {
            object->unkAE6 = value->FUN_00982F20((char *)context) ? 1 : 2;
            return true;
        }
        if (name->FUN_0091F920("disableFocusKeys"))
        {
            object->unkAE7 = value->FUN_00982F20((char *)context) ? 1 : 2;
            return true;
        }
        if (name->FUN_0091F920("modalClip"))
        {
            Input *input = value->FUN_00982CA0((char *)context);
            if (input && input->f94() == 2)
                object->FUN_00950D30(input);
            else
                object->FUN_00950D30(0);
            return true;
        }
    }
    return GASObject::SetMember(context, name, value, flags);
}
