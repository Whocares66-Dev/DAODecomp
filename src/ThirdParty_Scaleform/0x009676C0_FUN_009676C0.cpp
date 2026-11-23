#define GASValue GASFnCallValue
#include "GASFnCall.h"  // verified class header (tools/adopt.py)
#undef GASValue
#include "GASObjectInterface/MemberVisitor.h"  // verified class header (tools/adopt.py)
struct Outer;
struct RefOps { void (__thiscall *add)(Outer*); void (__fastcall *release)(Outer*, int); };
struct Outer { int pad[2]; RefOps* ops; char padC[0x6c]; };
struct Guard { Outer* p; ~Guard() throw() { if (p) p->ops->release(p, 0); } };
struct Inner { Outer* ToOuter(); };
char* __fastcall FUN_00983430(GASFnCall*, void*, unsigned);

struct InitVisitor : GASObjectInterface::MemberVisitor { GASFnCall* state; Outer* outer; InitVisitor(int, Outer*) throw(); virtual void Visit(TextRef*, GASValue*, int); virtual ~InitVisitor() throw() {} };
struct Object { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void Visit(void*, GASObjectInterface::MemberVisitor*, int) throw(); };
// Visits the initial object members using a retained outer object.
// FUNCTION: 0x009676C0
void FUN_009676C0(GASFnCall* state) throw() {
    Outer* outer = ((Inner*)state->unk08)->ToOuter();
    if (outer) outer->ops->add(outer);
    Guard guard = { outer };
    Object* object = (Object*)((RefThingCtor*)((char* (__thiscall *)(GASFnCall*, unsigned))FUN_00983430)(state, 0))->FUN_00983240(state->unk18);
    InitVisitor storage(state->unk18, outer);
    InitVisitor* visitor = (InitVisitor*)&storage;

    object->Visit((char*)visitor->state + 0x78, visitor, 0);

}









