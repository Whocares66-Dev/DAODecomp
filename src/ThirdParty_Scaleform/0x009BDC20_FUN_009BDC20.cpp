#include "GASEnvironment.h" // verified class header (tools/adopt.py)

struct RefObj
{
    int a, b, c, refs;
    void FUN_009802B0();
};
struct Node;

struct GASValue
{
    int *FUN_00983980(int *, GASEnvironment *, int) const;
};
struct ContextOwner
{
    bool FUN_0092A6D0(RefObj **, const char *);
    bool FUN_009BD2B0(Node **, const char *);
};
;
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
struct GASObject
{
    char pad[0x24];
    Weak *weak;
    Movie *movie;
    bool vfunction5(GASEnvironment *, RefObj **, GASValue *, int);
};
struct GASStageCtorFunction : GASObject
{
    bool FUN_009BDC20(GASEnvironment *, RefObj **, GASValue *, int);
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
        bool result = GASObject::vfunction5(env, name, value, flags);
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
