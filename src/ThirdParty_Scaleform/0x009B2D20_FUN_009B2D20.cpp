#pragma pack(push,4)
struct Value { unsigned char type; union { double number; int data[3]; }; __declspec(nothrow) Value() : type(0) {} __declspec(nothrow) Value(const Value& src) { FUN_00982A50(&src); } __declspec(nothrow) ~Value() throw() { if(type>=5) FUN_00983360(); } __declspec(nothrow) void FUN_00982A50(const Value*); __declspec(nothrow) void FUN_00983360() throw(); __declspec(nothrow) void FUN_00983480(const Value*); __declspec(nothrow) double FUN_00983A20(void*); };
#pragma pack(pop)
struct Interface { virtual void f0(); virtual void f1(); virtual int f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual bool f18(); };
struct Object { virtual void f0(); __declspec(nothrow) virtual void f1(void*,Value*); };
struct State { int unk0; Value* result; Interface* iface; int pad[3]; void* args; int count; __declspec(nothrow) char* FUN_00983430(unsigned); };
// Converts an argument to a number or delegates to an object's method.
// FUNCTION: 0x009B2D20
__declspec(nothrow) void FUN_009B2D20(State* s) {
 if (s->iface && s->iface->f2()==9 && !s->iface->f18()) {
  Object* obj = s->iface ? (Object*)((char*)s->iface-16) : 0;
  Value v(s->count > 0 ? *(Value*)s->FUN_00983430(0) : Value());
  obj->f1(s->args,&v);
  s->result->FUN_00983480(&v);
 } else {
  double n = s->count == 0 ? 0.0 : ((Value*)s->FUN_00983430(0))->FUN_00983A20(s->args);
  Value* result=s->result;
  if(result->type>=5) result->FUN_00983360();
  result->type=3; result->number=n;
 }
}
