#include <windows.h>
#include "GASEnvironment.h" // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x009CA210_FUN_009CA210.cpp
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct StringData
{
    unsigned len, cap;
    volatile LONG refs;
    char text[1];
};
struct RCPtr
{
    StringData *p;
    void FUN_0090F970(const char *);
};
struct Object
{
    StringData *p;
    Object *FUN_0090F2A0(const char *);
};
struct RefObj
{
    const char *text;
    int a, b;
    volatile int refs;
    void FUN_009802B0();
};
struct GASValue
{
    unsigned char type;
    int value;
    int padding[2];
    int *FUN_00983980(int *, GASEnvironment *, int) const;
};
int **__fastcall FUN_0090F280(int **);
void __fastcall FUN_0090FC30(StringData **);
void FUN_00930AD0(const char *, unsigned, StringData **);
void *__fastcall FUN_00930D10(GASEnvironment *);
RefObj *__fastcall FUN_00980310(void *, void *, const char *, int, unsigned);
RefObj *__fastcall FUN_009803E0(void *, void *, const char *, unsigned);
__forceinline LONG addRefCount(volatile LONG *p, LONG delta)
{
    LONG old = InterlockedExchangeAdd(p, delta);
    return old + delta;
}
__forceinline void releaseData(StringData *p)
{
    if (addRefCount(&p->refs, -1) == 0)
        GMemory::Free(p);
}
__forceinline void releaseStr(RefObj *p)
{
    --p->refs;
    if (*(unsigned *)&p->refs == 0)
        p->FUN_009802B0();
}
__forceinline void releaseObj(RefObj *p)
{
    if (--p->refs == 0)
        p->FUN_009802B0();
}
// Builds a capabilities query string and interns the result.
// FUNCTION: 0x009CA210
RefObj **FUN_009CA210(RefObj **__restrict out, GASEnvironment *env)
{
    GASEnvironment *saved = env;
    RCPtr &result = *(RCPtr *)&env;
    FUN_0090F280((int **)&result.p);
    result.FUN_0090F970("A=f");
    result.FUN_0090F970("&SA=f");
    result.FUN_0090F970("&SV=f");
    result.FUN_0090F970("&EV=f");
    result.FUN_0090F970("&IME=");
    void *host = FUN_00930D10(saved);
    host = (char *)host + 16;
    void *feature = (*(void *(__thiscall ***)(void *, int))host)[3](host, 26);
    if (feature)
    {
        (*(void(__fastcall ***)(void *, int))((char *)feature + 8))[1](feature, 0);
        result.FUN_0090F970("t");
    }
    else
        result.FUN_0090F970("f");
    result.FUN_0090F970("&MP3=f");
    result.FUN_0090F970("&AE=f");
    result.FUN_0090F970("&VE=f");
    result.FUN_0090F970("&ACC=f");
    result.FUN_0090F970("&PR=f");
    result.FUN_0090F970("&SP=f");
    result.FUN_0090F970("&SB=f");
    result.FUN_0090F970("&DEB=f");
    result.FUN_0090F970("&V=");
    struct
    {
        StringData *temp;
        Object os, model, ver;
        int *str;
        GASValue v;
        struct
        {
            int a, b, c, d, e, f, g, h, i, j;
            float k, l;
            int m;
        } info;
    } locals;
    StringData *&temp = locals.temp;
    Object &os = locals.os;
    Object &model = locals.model;
    Object &ver = locals.ver;
    int *&str = locals.str;
    GASValue &v = locals.v;
    FUN_0090F280((int **)&temp);
    char *base = (char *)saved->unk78 + 16;
    __assume(base);
    RefObj *p = ((RefObj * (__thiscall *)(void *, const char *, int, unsigned)) FUN_00980310)(base + 0x22c,
                                                                                              "WIN 8,0,0,0", 11, 0);
    p->refs++;
    p->refs++;
    releaseObj(p);
    ver.FUN_0090F2A0(p->text);
    releaseObj(p);
    FUN_00930AD0(ver.p->text, ver.p->len & 0x7fffffff, &temp);
    result.FUN_0090F970(temp->text);
    result.FUN_0090F970("&M=");
    FUN_0090FC30(&temp);
    base = (char *)saved->unk78 + 16;
    __assume(base);
    p = ((RefObj * (__thiscall *)(void *, const char *, int, unsigned)) FUN_00980310)(base + 0x22c, "Scaleform Windows",
                                                                                      17, 0);
    p->refs++;
    p->refs++;
    releaseObj(p);
    model.FUN_0090F2A0(p->text);
    releaseObj(p);
    FUN_00930AD0(model.p->text, model.p->len & 0x7fffffff, &temp);
    result.FUN_0090F970(temp->text);
    locals.info.k = locals.info.l = 1.0f;
    locals.info.a = 0;
    locals.info.b = 0;
    locals.info.c = locals.info.d = 0;
    locals.info.e = locals.info.f = 1;
    locals.info.g = locals.info.h = locals.info.i = locals.info.j = 0;
    locals.info.m = 0;
    host = FUN_00930D10(saved);
    (*(void(__thiscall ***)(void *, void *))host)[21](host, &locals.info);
    result.FUN_0090F970("&R=");
    v.type = 4;
    v.value = locals.info.a;
    result.FUN_0090F970((const char *)**(int **)v.FUN_00983980((int *)&str, saved, -1));
    releaseStr((RefObj *)str);
    if (v.type >= 5)
        ((Value *)&v)->FUN_00983360();
    result.FUN_0090F970("x");
    v.type = 4;
    v.value = locals.info.b;
    result.FUN_0090F970((const char *)**(int **)v.FUN_00983980((int *)&str, saved, -1));
    releaseStr((RefObj *)str);
    if (v.type >= 5)
        ((Value *)&v)->FUN_00983360();
    result.FUN_0090F970("&DP=72");
    result.FUN_0090F970("&COL=color");
    result.FUN_0090F970("&AR=1.0");
    result.FUN_0090F970("&OS=");
    FUN_0090FC30(&temp);
    base = (char *)saved->unk78 + 16;
    __assume(base);
    p = ((RefObj * (__thiscall *)(void *, const char *, int, unsigned)) FUN_00980310)(base + 0x22c, "Windows", 7, 0);
    p->refs++;
    p->refs++;
    releaseObj(p);
    os.FUN_0090F2A0(p->text);
    releaseObj(p);
    FUN_00930AD0(os.p->text, os.p->len & 0x7fffffff, &temp);
    result.FUN_0090F970(temp->text);
    result.FUN_0090F970("&L=en");
    result.FUN_0090F970("&PT=External");
    result.FUN_0090F970("&AVD=f");
    result.FUN_0090F970("&LFD=f");
    result.FUN_0090F970("&WD=f");
    StringData *__restrict data = result.p;
    unsigned length = data->len & 0x7fffffff;
    char *pool = (char *)saved->unk78;
    p = ((RefObj * (__thiscall *)(void *, const char *, unsigned)) FUN_009803E0)(pool + 0x23c, data->text, length);
    RefObj **__restrict ret = out;
    __assume(ret);
    *ret = p;
    ++*(int *)&p->refs;
    releaseData(os.p);
    releaseData(model.p);
    releaseData(ver.p);
    releaseData(temp);
    releaseData(result.p);
    return out;
}
