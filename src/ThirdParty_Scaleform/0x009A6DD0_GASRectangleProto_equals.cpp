struct Context;
struct Argument;
struct Object;
struct Value { unsigned char type; char pad[3]; bool boolean; void FUN_00983360(); Object* FUN_00983120(Context*); };
struct Dispatch { virtual void f0(); virtual void f1(); virtual int GetType(); };
struct Ref { void (__thiscall *AddRef)(Object*); void (__fastcall *Release)(Object*, int); };
struct Object { char pad[8]; Ref* ref; char padC[4]; Dispatch dispatch; };
struct State { char pad0[4]; Value* result; char* self; char padC[12]; Context* context; int count; Value* FUN_00983430(unsigned); bool FUN_00982E20(int); };
struct FUN_00982E40 { void Run(const char*, int, int); };
struct FUN_009A6860_Class { void FUN_009A6860(Argument*, double*); };
class GASRectangleProto { public: static void equals(void*); };
// FUNCTION: 0x009A6DD0
void GASRectangleProto::equals(void* param) {
 State* s = (State*)param;
 bool result = false;
 if (s->count > 0) {
  Object* obj = s->FUN_00983430(0)->FUN_00983120(s->context);
  if (obj && obj->dispatch.GetType() == 17) {
   if (!s->FUN_00982E20(17)) { ((FUN_00982E40*)s)->Run("Rectangle",0,0); return; }
   FUN_009A6860_Class* self = s->self ? (FUN_009A6860_Class*)(s->self - 16) : 0;
   obj->ref->AddRef(obj);
   struct { double b[4], a[4]; } rect;
   self->FUN_009A6860((Argument*)s->context, rect.a);
   ((FUN_009A6860_Class*)obj)->FUN_009A6860((Argument*)s->context, rect.b);
   result = rect.a[0] == rect.b[0] && rect.a[2] == rect.b[2] && rect.a[1] == rect.b[1] && rect.a[3] == rect.b[3];
   obj->ref->Release(obj, 0);
  }
 }
 Value* v = s->result;
 v->FUN_00983360();
 v->boolean = result;
 v->type = 2;
}



