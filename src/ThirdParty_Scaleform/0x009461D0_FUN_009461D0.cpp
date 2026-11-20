char __fastcall FUN_00944420(const char* value);
struct Value { int pad[3]; int a, b, c; };
struct Arg { char pad[0x1c]; int kind; char pad20[8]; Value** value; };
struct Obj {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual char* f10(int*);
 char pad[0x28]; unsigned char flags;
 int FUN_009461D0(Arg* arg);
 __forceinline void Select(Arg*& arg, int& result);
};
__forceinline void Obj::Select(Arg*& arg, int& result) {
 Value* v = *arg->value;
 int b = v->b;
 int a = v->a;
 if ((a < 0) != (b < 0) && v->c < 0) {
 if (a < 0) a = b;
 arg = 0;
 char* data = f10((int*)&arg);
 if (a < (int)arg && !FUN_00944420(data + a * 40)) { result = -1; return; }
 result = a;
 }
}
// Selects a nonnegative index when exactly one of two values is negative.
// FUNCTION: 0x009461D0
int Obj::FUN_009461D0(Arg* arg) {
 int result = -1;
 if ((flags & 0x40) && arg->kind == 1) Select(arg, result);
 return result;
}
