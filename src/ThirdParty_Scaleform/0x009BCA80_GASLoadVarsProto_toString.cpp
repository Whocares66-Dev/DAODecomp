#include <windows.h>
namespace GMemory { void __stdcall Free(void*) throw(); }
struct Data { unsigned len, cap; volatile LONG refs; char text[1]; };
struct String { Data* data; String() throw(); unsigned FUN_0090EEA0() throw(); void FUN_0090FFD0(int,int) throw(); ~String() throw() { Data* p=data; if (InterlockedExchangeAdd(&p->refs,-1)-1==0) GMemory::Free(p); } };
struct RefObj { char* text; int a,b,refs; void FUN_009802B0() throw(); };
struct Slice { const char* text; unsigned len; };
struct Receiver { RefObj* FUN_009803E0(Slice) throw(); };
struct GASStringContext { char pad[0x23c]; Receiver receiver; };
struct GASEnvironment { char pad[0x78]; GASStringContext* context; };
struct GASObjectInterface { struct MemberVisitor { virtual ~MemberVisitor() throw() {} }; virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0c(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1c(); virtual void vf20(); virtual void vf24(); virtual void vf28(GASStringContext**, MemberVisitor*, int) throw(); };
struct GASLoadVarsObject { char pad[0x10]; GASObjectInterface iface; };
struct GASValue { unsigned char type; char pad[3]; RefObj* value; void FUN_00983360() throw(); };
struct GASFnCall { int unk; GASValue* result; GASObjectInterface* object; char pad[0xc]; GASEnvironment* env; bool FUN_00982E20(int); void FUN_00982E40(const char*,int,int); };
struct Visitor : GASObjectInterface::MemberVisitor { GASEnvironment* env; String* str; Visitor(GASEnvironment*,String*) throw(); ~Visitor() throw() {} };
struct GASLoadVarsProto { static void toString(GASFnCall*) throw(); };
// FUNCTION: 0x009BCA80
void GASLoadVarsProto::toString(GASFnCall* fn) throw() {
 if (!fn->FUN_00982E20(0x1b)) { fn->FUN_00982E40("LoadVars",0,0); return; }
 GASLoadVarsObject* obj = fn->object ? (GASLoadVarsObject*)((char*)fn->object - 0x10) : 0;
 String str;
 Visitor visitor(fn->env,&str);
 obj->iface.vf28(&fn->env->context,&visitor,0);
 str.FUN_0090FFD0(str.FUN_0090EEA0()-1,1);
 GASStringContext* context = fn->env->context;
 Data* data = str.data;
 unsigned len = data->len & 0x7fffffff;
 const char* text = data->text;
 Slice slice; slice.len=len; slice.text=text;
 RefObj* s=context->receiver.FUN_009803E0(slice);
 ++*(volatile int*)&s->refs;
 GASValue* result=fn->result;
 if (result->type>=5) result->FUN_00983360();
 result->type=5; result->value=s; ++*(volatile int*)&s->refs;
 if (--*(volatile int*)&s->refs==0) s->FUN_009802B0();
}







