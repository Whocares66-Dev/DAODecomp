struct Context;
struct Value { unsigned char type; union { bool boolean; int a; }; int b,c; void FUN_00983360(); double FUN_00983A20(Context*); };
struct State { char pad[4]; Value* result; char* object; char padC[12]; Context* context; bool FUN_00982E20(int); };
struct FUN_00982E40 { void Run(const char*, int, int); };
struct ScaleformWrapper { void SetProperties(char*, Value*); };
class GASRectangleProto { public: static void isEmpty(void*); };
static __forceinline bool isnanvalue(double d) { union { double d; unsigned __int64 i; } u; u.d=d; return (u.i & 0x7ff0000000000000ui64)==0x7ff0000000000000ui64 && (u.i & 0x000fffffffffffffui64)!=0; }
// FUNCTION: 0x009A72F0
void GASRectangleProto::isEmpty(void* param) {
 State* p=(State*)param;
 bool result=false;
 if (!p->FUN_00982E20(17)) { ((FUN_00982E40*)p)->Run("Rectangle",0,0); return; }
 ScaleformWrapper* self = p->object ? (ScaleformWrapper*)(p->object-16) : 0;
 struct { Value a,b,c,d; } v; Value* values=&v.a; v.a.type=0; v.b.type=0; v.c.type=0; v.d.type=0;
 self->SetProperties((char*)p->context+0x78, values);
 if (isnanvalue(values[2].FUN_00983A20(p->context)) || isnanvalue(values[3].FUN_00983A20(p->context))) result=true;
 else { values[0].FUN_00983A20(p->context); values[1].FUN_00983A20(p->context); struct { double w,h; } rect; rect.w=values[2].FUN_00983A20(p->context); rect.h=values[3].FUN_00983A20(p->context); result = ((volatile double&)rect.w) <= 0 || rect.h <= 0; }
 Value* out=p->result; out->FUN_00983360(); out->type=2; out->boolean=result; Value* q=values+4; for (int i=3; i>=0; --i) { --q; if (q->type>=5) q->FUN_00983360(); }
}




