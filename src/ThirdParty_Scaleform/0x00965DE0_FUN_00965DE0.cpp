struct FUN_00965DE0_Context;
struct Callback { virtual void unused(); virtual void invoke(FUN_00965DE0_Context*); };
struct Collection { Callback** items; unsigned count; };
struct Provider {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
 virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
 virtual void f8(); virtual void f9(); virtual void f10();
 virtual bool get(Collection*, int);
};
struct Hooks { void (__fastcall *begin)(FUN_00965DE0_Context*); void (__fastcall *end)(FUN_00965DE0_Context*, int); };
struct FUN_00965DE0_Context {
 int pad0[2]; Hooks* hooks; int padC[35]; Provider* provider; int pad9C[7]; char* flags;
 void FUN_00965DE0(int);
};
// Invokes callbacks for an unprocessed index and marks it processed.
// FUNCTION: 0x00965DE0
void FUN_00965DE0_Context::FUN_00965DE0(int index) {
 if (!flags[index]) {
  hooks->begin(this);
  Collection list = {0, 0};
  if (provider->get(&list, index) && list.count > 0) {
   for (unsigned i = 0; i < list.count; ++i) list.items[i]->invoke(this);
   flags[index] = 1;
  }
  hooks->end(this, 0);
 }
}
