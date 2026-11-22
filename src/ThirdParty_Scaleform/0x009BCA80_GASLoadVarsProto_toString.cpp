#include <windows.h>
#include <new>
#include "GASFnCall.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface/MemberVisitor.h"  // verified class header (tools/adopt.py)
namespace EnvironmentDeclarations {
#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
}
namespace InterfaceDeclarations {
#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
}
struct StringData { unsigned len, cap; volatile LONG refs; char text[1]; };
struct String { StringData* data; String() throw(); unsigned FUN_0090EEA0() throw(); void FUN_0090FFD0(int,int) throw(); ~String() throw() { StringData* p=data; if (InterlockedExchangeAdd(&p->refs,-1)-1==0) EnvironmentDeclarations::GMemory::Free(p); } };
struct RefObj { char* text; int a,b,refs; void FUN_009802B0() throw(); };
struct Slice { const char* text; unsigned len; };
struct Receiver { RefObj* FUN_009803E0(Slice) throw(); };
struct GASStringContext { char pad[0x23c]; Receiver receiver; };
struct GASLoadVarsObject { char pad[0x10]; };
struct FnCallMethods : GASFnCall { bool FUN_00982E20(int); void FUN_00982E40(const char*,int,int); };
struct Visitor : GASObjectInterface::MemberVisitor { EnvironmentDeclarations::GASEnvironment* env; String* str; Visitor(EnvironmentDeclarations::GASEnvironment*,String*) throw(); virtual void vfunction1() {} ~Visitor() throw() {} };
struct GASLoadVarsProto { static void toString(GASFnCall*) throw(); };
// FUNCTION: 0x009BCA80
void GASLoadVarsProto::toString(GASFnCall* fn) throw() {
 if (!static_cast<FnCallMethods*>(fn)->FUN_00982E20(0x1b)) { static_cast<FnCallMethods*>(fn)->FUN_00982E40("LoadVars",0,0); return; }
 GASLoadVarsObject* obj = fn->unk08 ? (GASLoadVarsObject*)((char*)fn->unk08 - 0x10) : 0;
 String str;
 Visitor visitor((EnvironmentDeclarations::GASEnvironment*)fn->unk18,&str);
 InterfaceDeclarations::GASObjectInterface* iface = (InterfaceDeclarations::GASObjectInterface*)((char*)obj + 0x10);
 typedef void (__thiscall *VisitMembers)(InterfaceDeclarations::GASObjectInterface*, GASStringContext**, GASObjectInterface::MemberVisitor*, int);
 ((VisitMembers*)*(void**)iface)[10](iface,(GASStringContext**)&((EnvironmentDeclarations::GASEnvironment*)fn->unk18)->unk78,&visitor,0);
 str.FUN_0090FFD0(str.FUN_0090EEA0()-1,1);
 GASStringContext* context = (GASStringContext*)((EnvironmentDeclarations::GASEnvironment*)fn->unk18)->unk78;
 StringData* data = str.data;
 unsigned len = data->len & 0x7fffffff;
 const char* text = data->text;
 Slice slice; slice.len=len; slice.text=text;
 RefObj* s=context->receiver.FUN_009803E0(slice);
 ++*(volatile int*)&s->refs;
 InterfaceDeclarations::GASValue* result=(InterfaceDeclarations::GASValue*)fn->unk04;
 if (result->type>=5) result->FUN_00983360();
 result->type=5; result->data0=(int)s; ++*(volatile int*)&s->refs;
 if (--*(volatile int*)&s->refs==0) s->FUN_009802B0();
}
