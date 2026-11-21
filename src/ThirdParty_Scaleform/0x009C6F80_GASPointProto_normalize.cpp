#include <math.h>
struct Context { int pad[30]; int unk78; };
struct Value { unsigned char type; int pad[3]; void FUN_00982A50(const Value*); double FUN_00983A20(Context*); void FUN_00983360(); };
struct State { int pad0[2]; char* self; int padC[3]; Context* context; int count; bool FUN_00982E20(int); char* FUN_00983430(unsigned); };
struct FUN_00982E40 { void Run(const char*, int, int); };
struct Holder { void Run(Context*, double*); };
struct FUN_009C67D0 { void Run(Context*, double*); };
struct FUN_009C6770 { void Run(int*, char*); };
Value* __fastcall FUN_00982A50(Value*, void*, const Value*);
extern char DAT_00C3FC0C[];
class GASPointProto { public: static void normalize(void*); };
// FUNCTION: 0x009C6F80
void GASPointProto::normalize(void* param) {
 State* s = (State*)param;
 if (!s->FUN_00982E20(16)) { ((FUN_00982E40*)s)->Run("Point",0,0); return; }
 Holder* h = s->self ? (Holder*)(s->self - 16) : 0;
 if (s->count > 0) {
  Value v;
  v.FUN_00982A50((Value*)s->FUN_00983430(0));
  double p[2];
  h->Run(s->context, p);
  double n = v.FUN_00983A20(s->context);
  double scale = n / sqrt(p[1]*p[1] + p[0]*p[0]);
  p[0] *= scale; p[1] *= scale;
  ((FUN_009C67D0*)h)->Run(s->context, p);
  if (v.type >= 5) v.FUN_00983360();
 } else ((FUN_009C6770*)h)->Run(&s->context->unk78, DAT_00C3FC0C);
}

