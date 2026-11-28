// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GRefCount.h"
#include "GFxLoadXMLTask.h"
#include "gfx/GFxObject.h"

__declspec(nothrow) __forceinline void AddRef(RcObj *p)
{
    p->vt->f0(p);
}

__declspec(nothrow) __forceinline void Release(RcObj *p)
{
    p->vt->f1(p, 0);
}

// From src/ThirdParty_Scaleform/0x0094F800_FUN_0094F800.cpp
// FUNCTION: 0x0094F800
GFxLoadXMLTask::GFxLoadXMLTask(RcObj *p1, Counted **p2, Counted **p3, int w0, int w1, int w2, int w3, RcPtr p8)
{
    GASValue &p4 = reinterpret_cast<GASValue &>(w0);
    if (p1)
        ::AddRef(p1);
    unk18 = p1;
    unk1C = *p2;
    InterlockedExchangeAdd(&unk1C->rc, 1);
    unk20 = *p3;
    InterlockedExchangeAdd(&unk20->rc, 1);
    RcObj *q = p8.p;
    if (q)
    {
        ::AddRef(q);
        q = p8.p;
    }
    unk24 = q;
    unk28 = 0;
    if (q)
        ::Release(q);
    if (p4.GetType() >= GASValue::STRING)
        p4.DropRefs();
}

// FUNCTION: 0x0094FA20 GFxLoadXMLTask::`scalar deleting destructor'

// From src/ThirdParty_Scaleform/0x00952420_FUN_00952420.cpp
// FUNCTION: 0x00952420
void GFxLoadXMLTask::v1()
{
    struct
    {
        int *result;
        int b;
        Ref *refs[2];
    } locals;
    Ref *a = locals.refs[0] = (Ref *)unk20;
    locals.b = 5;
    InterlockedExchangeAdd(&a->refs, 1);
    Ref *c = locals.refs[1] = (Ref *)unk1C;
    InterlockedExchangeAdd(&c->refs, 1);

    FUN_0090F280(&locals.result);
    ((Data *)unk18)->FUN_0091DDC0(&locals.result, &locals.b);
    ((Callback *)unk24)->v1(locals.result + 3, ((Data *)unk18)->unk10->unk10);
    InterlockedExchange(&unk28, 1);
    Ref *r = (Ref *)locals.result;
    if (InterlockedExchangeAdd(&r->refs, -1) - 1 == 0)
        GMemory::Free(r);
    r = locals.refs[1];
    if (InterlockedExchangeAdd(&r->refs, -1) - 1 == 0)
        GMemory::Free(r);
    r = locals.refs[0];
    if (InterlockedExchangeAdd(&r->refs, -1) - 1 == 0)
        GMemory::Free(r);
}
