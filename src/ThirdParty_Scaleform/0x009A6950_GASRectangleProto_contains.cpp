#include <intrin.h>
struct Context; struct Argument;
#pragma pack(push,4)
struct Value { unsigned char type; unsigned char p1,p2,p3; union { unsigned char boolean; double number; int extra[3]; }; void FUN_00982A50(const Value*); void FUN_00983360(); double FUN_00983A20(Context*); };
#pragma pack(pop)
Value* __fastcall FUN_00982A50(Value*,void*,const Value*);
struct State { char pad0[4]; Value* result; char* self; char padC[12]; Context* context; int count; Value* FUN_00983430(unsigned); bool FUN_00982E20(int); };
struct FUN_00982E40 { void Run(const char*,int,int); };
struct FUN_009A6860_Class { void FUN_009A6860(Argument*,double*); };
class GASRectangleProto { public: static void contains(void*); };
// FUNCTION: 0x009A6950
void GASRectangleProto::contains(void* param) {
 State* s=(State*)param; int result=1;
 if(s->count>1) {
  struct { Value y,x; double a,b,c,d; } args;
  args.x.FUN_00982A50(s->FUN_00983430(0));
  args.y.FUN_00982A50(s->FUN_00983430(1));
  if(!s->FUN_00982E20(17)) { ((FUN_00982E40*)s)->Run("Rectangle",0,0); if(args.y.type>=5) args.y.FUN_00983360(); if(args.x.type>=5) args.x.FUN_00983360(); return; }
  else {
   FUN_009A6860_Class* self=s->self?(FUN_009A6860_Class*)(s->self-16):0;
   self->FUN_009A6860((Argument*)s->context,&args.a);
   double x=args.x.FUN_00983A20(s->context); double y=args.y.FUN_00983A20(s->context);
   if(x==args.c) x+=1; if(y==args.d) y+=1;
   result = args.c>=x && args.a<=x && args.d>=y && args.b<=y;
   Value* v=s->result; v->FUN_00983360(); v->boolean=result; v->type=2;
  }
  if(args.y.type>=5) { _ReadWriteBarrier(); args.y.FUN_00983360(); }
  if(args.x.type>=5) { _ReadWriteBarrier(); args.x.FUN_00983360(); }
 } else { Value* v=s->result; v->FUN_00983360(); v->type=2; v->boolean=false; }
}



