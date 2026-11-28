#include "GASEnvironment.h" // verified class header (tools/adopt.py)

struct GASObject
{
    virtual ~GASObject() throw()
    {
    }
    int unk4, unk8, unkC;
};

extern int DAT_00B4EB80;
template <class A, class B> struct GASPrototype : A, B
{
    virtual ~GASPrototype() throw()
    {
    }
    GASPrototype(int *p, int a, int b);
};
struct GASFunctionProto : GASPrototype<GASObject, GASEnvironment>
{
    int unk20, unk24, unk28;
    void FUN_009825D0(int *p, int *name, int a) throw();
    GASFunctionProto(int *p, int a, int b, char init);
};
// Constructs the function prototype and optionally initializes its methods.
// From src/ThirdParty_Scaleform/0x009828C0_FUN_009828C0.cpp
// FUNCTION: 0x009828C0
GASFunctionProto::GASFunctionProto(int *p, int a, int b, char init) : GASPrototype<GASObject, GASEnvironment>(p, a, b)
{
    if (init)
        FUN_009825D0(p, &DAT_00B4EB80, a);
}

struct RefObj
{
    char pad[12];
    int refs;
    void FUN_009802B0() throw();
    __forceinline void AddRef()
    {
        ++refs;
    }
    __forceinline void Release()
    {
        if (--refs == 0)
            FUN_009802B0();
    }
};
struct GASValue;
struct GFxHolder;
struct ObjectPart
{
    virtual void unused() throw();
    virtual const char *get(GASEnvironment *) throw();
};
struct Object
{
    int pad[4];
    ObjectPart part;
};
struct Target
{
    virtual void f0() throw();
    virtual void f1() throw();
    virtual void f2() throw();
    virtual void f3() throw();
    virtual void f4() throw();
    virtual void f5() throw();
    virtual void f6() throw();
    virtual void f7() throw();
    virtual void f8() throw();
    virtual void f9() throw();
    virtual void f10() throw();
    virtual void f11() throw();
    virtual void f12() throw();
    virtual bool get(void *, void *, GASValue *) throw();
};
struct FUN_009804B0Receiver
{
    RefObj *FUN_009804B0(const char *) throw();
};
struct EnvData
{
    char pad[0x144];
    char unk144;
    char pad145[0xf7];
    FUN_009804B0Receiver strings;
};
struct GASValue
{
    union {
        unsigned char type;
        int tag;
    };
    Object *object;
    int unk8;
    int unkC;
    GASValue *FUN_00982A50(const GASValue *) throw();
    Target *FUN_00983240(GASEnvironment *) throw();
    RefObj **FUN_00982D00(GASEnvironment *) throw();
    int *FUN_00983980(int *, GASEnvironment *, int) const;
    void FUN_00983360() throw();
    GASValue FUN_00983FA0(GASEnvironment *, int) throw();
    GASValue()
    {
        type = 0;
    }
    GASValue(const GASValue &v) throw()
    {
        FUN_00982A50(&v);
    }
    ~GASValue() throw()
    {
        if (type >= 5)
            FUN_00983360();
    }
};
bool FUN_00934040(GASValue *, GASValue *, void *, GASEnvironment *, int, int, int) throw();
// Resolves a tagged value in an environment and copies the result.
// From src/ThirdParty_Scaleform/0x00983FA0_FUN_00983FA0.cpp
// FUNCTION: 0x00983FA0
GASValue GASValue::FUN_00983FA0(GASEnvironment *env, int unused) throw()
{
    if (type != 6 && type != 7 && type != 8)
    {
        return *this;
    }
    GASValue value;
    Target *target = FUN_00983240(env);

    bool found = false;
    if (env && target)
    {
        EnvData *data = (*(EnvData **)((char *)env + 0x78));
        found = target->get(((char *)env + 0x78), &data->unk144, &value);
    }
    if (found)
    {
        GASValue result;
        FUN_00934040(&value, &result, target, env, 0, 0, 0);
        return result;
    }
    else
    {
        GASValue result;
        const char *text;
        if (type == 7 && object)
        {
            RefObj **p = FUN_00982D00(env);
            if (result.type >= 5)
                result.FUN_00983360();
            result.type = 5;
            RefObj *q = *p;
            result.object = (Object *)q;
            q->AddRef();
        }
        else if (type == 6 && object && (text = object->part.get(env)) != 0)
        {
            env = (GASEnvironment *)(*(EnvData **)((char *)env + 0x78));
            RefObj *p = ((EnvData *)env)->strings.FUN_009804B0(text);
            p->AddRef();
            if (result.type >= 5)
                result.FUN_00983360();
            result.type = 5;
            result.object = (Object *)p;
            p->AddRef();
            int *count = &p->refs;
            --*count;
            if (*count == 0)
                p->FUN_009802B0();
        }
        else
        {
            RefObj *temp;
            RefObj **p = (RefObj **)FUN_00983980((int *)&temp, env, -1);
            if (result.type >= 5)
                result.FUN_00983360();
            result.type = 5;
            RefObj *q = *p;
            result.object = (Object *)q;
            q->AddRef();
            temp->Release();
        }
        return result;
    }
}
