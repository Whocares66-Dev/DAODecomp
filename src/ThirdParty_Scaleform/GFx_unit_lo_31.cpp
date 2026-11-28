#include "GASGlobalContext.h" // verified class header (tools/adopt.py)
#include "GASEnvironment.h"   // verified class header (tools/adopt.py)

struct Ref
{
    int unk0[3];
    int count;
};
struct VTable
{
    void(__thiscall *addref)(void *);
};
struct Object
{
    int unk0[2];
    VTable *unk8;
};
struct Counter
{
    int count;
};
struct GASValue
{
    int unk0[3];
    void FUN_00980E00(const GASValue *, unsigned char);
};
struct Source
{
    Ref *ref;
    Object *object;
    Counter *counter;
    GASValue value;

    __forceinline Source(const Source &other)
    {
        const Source *src = &other;
        ref = src->ref;
        ++ref->count;
        Object *o = src->object;
        if (o)
            o->unk8->addref(o);
        object = src->object;
        Counter *c = src->counter;
        if (c)
            ++c->count;
        counter = src->counter;
        value.FUN_00980E00(&src->value, 0);
    }
};
struct Destination
{
    int nextIndex;
    Source data;
    Destination *FUN_00953840(Source *, int);
};
// Copies a hash entry and sets its chain index; the concrete class name is
// unknown.
// From src/ThirdParty_Scaleform/0x00953840_FUN_00953840.cpp
// FUNCTION: 0x00953840
Destination *Destination::FUN_00953840(Source *src, int next)
{
    nextIndex = next;
    data.Source::Source(*src);
    return this;
}

struct Log;
struct GASLoadVarsObject;

struct RefObj;
struct GASString
{
    RefObj *data;
};
struct RefObj
{
    int length, unk4, unk8, refs;
    void FUN_009802B0();
    __forceinline void Release()
    {
        --refs;
        if (refs == 0)
            FUN_009802B0();
    }
};
struct StringManager
{
    char pad[0x23c];
    RefObj *FUN_009803E0(const char *, int);
};
struct Movie
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual GASEnvironment *f5c();
};
GASLoadVarsObject *__fastcall FUN_00983120(Value *, void *, Log *);
struct LookupData;
struct ScaleformOwner
{
    GASLoadVarsObject *Method(LookupData *);
};
struct Arg
{
    char pad[0x10];
    int key;
    ScaleformOwner *owner;
    char pad18[0x14];
    Value value;
};
#pragma pack(push, 4)
struct GASLoadVarsObject
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual int vf94();
    int unk4;
    void **refs;
    char pad0c[0x24];
    double time;
    double total;
    char pad40[0x2c];
    int unk6c;
    void FUN_009BCB80(GASEnvironment *, const GASString &);
};
#pragma pack(pop)
struct LookupData
{
    char pad[0x24];
    Movie *movie;
    GASLoadVarsObject *FUN_0094E080(int);
    GASLoadVarsObject *FUN_009558B0(void *, int);
    void FUN_00955E30(Arg *, void *, GASString *, int);
};
void FUN_009BC620(GASEnvironment *, int *, GASString *);
__forceinline GASLoadVarsObject *Retain(GASLoadVarsObject *obj)
{
    if (obj)
        ((void(__thiscall *)(GASLoadVarsObject *))obj->refs[0])(obj);
    return obj;
}
// Processes a received string and updates the target load variables object.
// From src/ThirdParty_Scaleform/0x00955E30_FUN_00955E30.cpp
// FUNCTION: 0x00955E30
void LookupData::FUN_00955E30(Arg *arg, void *p, GASString *str, int n)
{
    GASLoadVarsObject *obj;
    if (((GASLoadVarsObject * (__thiscall *)(Value *, Log *)) FUN_00983120)(&arg->value, 0))
    {
        obj = ((GASLoadVarsObject * (__thiscall *)(Value *, Log *)) FUN_00983120)(&arg->value, 0);
        GASEnvironment *env = movie->f5c();
        RefObj *text = str->data;
        int len = text->length & 0x7fffffff;
        GASGlobalContext *global = (GASGlobalContext *)env->unk78;
        GASString data;
        data.data = ((StringManager *)((char *)global + 0x23c))->FUN_009803E0((const char *)text + 12, len);
        ++data.data->refs;
        double amount = n;
        if (obj->total < 0.0)
            obj->total = 0.0;
        obj->time = amount;
        obj->total += amount;
        obj->FUN_009BCB80(env, data);
        data.data->Release();
    }
    else
    {
        if (arg->key == -1)
        {
            obj = arg->owner->Method(this);
            if (obj)
                ((void(__thiscall *)(GASLoadVarsObject *))obj->refs[0])(obj);
        }
        else
        {
            obj = Retain(FUN_0094E080(arg->key));
            if (!obj)
            {
                obj = FUN_009558B0(p, arg->key);
                if (!obj)
                    return;
            }
        }
        if (obj->vf94() == 0x1b)
        {
            double amount = n;
            if (obj->total < 0.0)
                obj->total = 0.0;
            obj->time = amount;
            obj->total += amount;
        }
        FUN_009BC620(movie->f5c(), &obj->unk6c, str);
        ((void(__fastcall *)(GASLoadVarsObject *, int))obj->refs[1])(obj, 0);
    }
}
