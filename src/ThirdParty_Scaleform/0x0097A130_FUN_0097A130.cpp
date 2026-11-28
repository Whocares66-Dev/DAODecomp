#include <intrin.h>
struct ScaleformInitData
{
    int f0, f1;
    char pad[0x70];
    ScaleformInitData();
};
struct State9E1B70
{
    char pad[0x70];
    State9E1B70();
};
struct ScaleformSettings00947160
{
    char pad[0x50];
};
ScaleformSettings00947160 *__fastcall FUN_00947160(ScaleformSettings00947160 *);
struct Ref
{
    char pad[8];
    struct VTable
    {
        void(__thiscall *addref)(Ref *);
    } *vt;
};
struct Config
{
    char pad[0x14];
    int a, b, c, d;
};
struct Object
{
    Config *config;
    int a, b, c, d, e;
    Ref *r1, *r2, *r3;
    ScaleformInitData init;
    State9E1B70 state;
    ScaleformSettings00947160 settings;
    int tail;
    char flag;
};
// Initializes settings and retains three optional references.
// FUNCTION: 0x0097A130
Object *__fastcall FUN_0097A130(Object *p, void *, Config *config, Ref *r1, Ref *r2, Ref *r3, int e, char flag)
{
    (Config *volatile &)p->config = config;
    p->a = 0x30;
    p->b = 3;
    p->c = 0x400;
    p->d = 0x400;
    p->e = e;
    Ref *x = (Ref *volatile &)r1;
    if (x)
        x->vt->addref(x);
    p->r1 = x;
    if (r2)
        r2->vt->addref(r2);
    p->r2 = r2;
    if (r3)
        r3->vt->addref(r3);
    p->r3 = r3;
    p->init.ScaleformInitData::ScaleformInitData();
    p->state.State9E1B70::State9E1B70();
    FUN_00947160(&p->settings);
    (volatile int &)p->tail = 0;
    p->flag = flag;
    Config *q = (Config *volatile &)p->config;
    if (q)
    {
        p->a = q->a;
        p->b = q->b;
        p->c = q->c;
        p->d = q->d;
    }
    p->init.f0 = p->c;
    p->init.f1 = p->d;
    return p;
}
