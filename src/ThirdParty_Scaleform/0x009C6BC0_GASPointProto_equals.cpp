struct Context;
struct Object;
struct State;
struct Value { unsigned char type; char pad[3]; bool boolean; void FUN_00983360(); };
struct Dispatch { virtual void f0(); virtual void f1(); virtual int GetType(); };
struct Object { char pad[16]; Dispatch dispatch; };
struct State { char pad0[4]; Value* result; char* self; char padC[12]; Context* context; int count; char* FUN_00983430(unsigned); bool FUN_00982E20(int); };
struct Holder { void Run(Context*, double*); };
struct FUN_00982E40 { void Run(const char*, int, int); };
struct GASValue { Object* FUN_00983120(Context*); };
char* __fastcall FUN_00983430(State*, void*, unsigned);
bool __fastcall FUN_00982E20(void*, void*, int);
void FUN_009C6A80(Context*, Object*, double*);
class GASPointProto { public: static void equals(void*); };
// FUNCTION: 0x009C6BC0
void GASPointProto::equals(void* param) {
 State* s = (State*)param;
 bool result = false;
 if (s->count > 0) {
  Object* obj = ((GASValue*)s->FUN_00983430(0))->FUN_00983120(s->context);
  if (obj && obj->dispatch.GetType() == 16) {
   if (!s->FUN_00982E20(16)) { ((FUN_00982E40*)s)->Run("Point",0,0); return; }
   Holder* holder = s->self ? (Holder*)(s->self - 16) : 0;
   double b[2], a[2];
   holder->Run(s->context, a);
   FUN_009C6A80(s->context, obj, b);
   result = a[0] == b[0] && a[1] == b[1];
  }
 }
 Value* v = s->result;
 v->FUN_00983360();
 v->boolean = result;
 v->type = 2;
}

