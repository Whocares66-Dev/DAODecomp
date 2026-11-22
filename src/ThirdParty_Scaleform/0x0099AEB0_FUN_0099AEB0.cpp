#include "GASEnvironment.h"  // verified class header (tools/adopt.py)

struct RefObj { char pad[12]; int refs; void FUN_009802B0(); };
struct CallbackState { int a,b,c; void FUN_00980BF0(); };


struct FUN_00980C80_owner { int a,b,c; void FUN_00980BA0(void*, unsigned char); void FUN_00980E50(const FUN_00980C80_owner&); };
struct GASValue {
 unsigned char type; unsigned value; int pad2[2];
 GASValue(int*,int*);
 GASValue* FUN_00983020(GASValue*, unsigned);
 int* FUN_00983980(int*, GASEnvironment*, int) const;
 void FUN_00983360();
};
struct Interface { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(void*, int*, GASValue*, bool*); };
struct Context { int unk0; GASValue* result; Interface* iface; char pad[12]; GASEnvironment* env; int count; GASValue* FUN_00983430(unsigned); };

// Invokes a callback with converted arguments and writes its success state.
// FUNCTION: 0x0099AEB0
void FUN_0099AEB0(Context* ctx) {
 int str; CallbackState arg; FUN_00980C80_owner opt; CallbackState temp;
 if (ctx->count >= 2) {
  

  ctx->FUN_00983430(0)->FUN_00983980(&str,ctx->env,-1);
  
  ctx->FUN_00983430(1)->FUN_00983020((GASValue*)&arg,(unsigned)ctx->env);
  if (arg.a) {
   
   opt.FUN_00980BA0(0,0);
   if (ctx->count >= 3) {
    GASValue* v2=ctx->FUN_00983430(2);
    if (v2->type == 8 || v2->type == 11) {
     
     opt.FUN_00980E50(*(FUN_00980C80_owner*)ctx->FUN_00983430(2)->FUN_00983020((GASValue*)&temp,(unsigned)ctx->env));
     temp.FUN_00980BF0();
    }
   }
   GASValue val((int*)&arg,(int*)&opt);
   bool flag=false;
   ctx->iface->f12((char*)ctx->env+0x78,&str,&val,&flag);
   GASValue* out=ctx->result;
   out->FUN_00983360(); out->type=2; *(unsigned char*)&out->value=1;
   if (val.type >= 5) val.FUN_00983360();
   ((CallbackState*)&opt)->FUN_00980BF0();
  } else {
   GASValue* out=ctx->result;
   out->FUN_00983360(); out->type=2; *(unsigned char*)&out->value=0;
  }
  arg.FUN_00980BF0();
  RefObj* ref=(RefObj*)str;
  if (--ref->refs == 0) ref->FUN_009802B0();
 } else {
  GASValue* out=ctx->result;
  out->FUN_00983360(); out->type=2; *(unsigned char*)&out->value=0;
 }
}


