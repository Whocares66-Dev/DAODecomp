struct Context;
struct Value { unsigned char type; int pad[3]; void FUN_00983480(const Value*); double FUN_00983A20(Context*); void FUN_00983360(); };
struct State { int pad0[2]; char* self; int padC[3]; Context* context; int count; bool FUN_00982E20(int); char* FUN_00983430(unsigned); };
struct FUN_00982E40 { void Run(const char*, int, int); };
struct Holder { void Run(Context*, double*); };
struct FUN_009C67D0 { void Run(Context*, double*); };
class GASPointProto { public: static void offset(void*); };
// FUNCTION: 0x009C6C90
void GASPointProto::offset(void* param) {
 State* s = (State*)param;
 if (!s->FUN_00982E20(16)) { ((FUN_00982E40*)s)->Run("Point",0,0); return; }
 Holder* h = s->self ? (Holder*)(s->self - 16) : 0;
 Value x, y;
 x.type = 0; y.type = 0;
 if (s->count > 0) {
  x.FUN_00983480((Value*)s->FUN_00983430(0));
  if (s->count > 1) y.FUN_00983480((Value*)s->FUN_00983430(1));
 }
 double p[2];
 h->Run(s->context, p);
 p[0] += x.FUN_00983A20(s->context);
 p[1] += y.FUN_00983A20(s->context);
 ((FUN_009C67D0*)h)->Run(s->context, p);
 if (y.type >= 5) y.FUN_00983360();
 if (x.type >= 5) x.FUN_00983360();
}
