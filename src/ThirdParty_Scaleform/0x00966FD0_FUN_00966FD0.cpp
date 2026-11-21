struct FUN_00965DE0_Context;
struct Callback {
 virtual void f0(); virtual void f1();
 virtual void invoke(FUN_00965DE0_Context*, int);
 virtual void other(FUN_00965DE0_Context*);
 virtual void f4(); virtual bool test();
};
struct Collection { Callback** items; unsigned count; };
struct Provider {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
 virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
 virtual void get(Collection*, unsigned);
};
struct Hooks { void (__fastcall *begin)(FUN_00965DE0_Context*); void (__fastcall *end)(FUN_00965DE0_Context*, int); };
struct FUN_00965DE0_Context {
 int pad0[2]; Hooks* hooks; int padC[35]; Provider* provider;
 void FUN_00965DE0(int);
 void FUN_00966FD0(unsigned, bool, bool, int);
};
int __fastcall FUN_00965D30(FUN_00965DE0_Context*);
// Dispatches callbacks for an index, optionally filtering them.
// FUNCTION: 0x00966FD0
void FUN_00965DE0_Context::FUN_00966FD0(unsigned index, bool mode, bool filter, int value) {
 if (this) hooks->begin(this);
 if (index >= (unsigned)FUN_00965D30(this)) {
  if (this) hooks->end(this, 0);
  return;
 }
 {
  FUN_00965DE0(index);
  Collection list;
  provider->get(&list, index);
  for (unsigned i=0; i<list.count; ++i) {
   Callback* cb = list.items[i];
   if (!filter || !cb->test()) {
    if (mode) cb->other(this);
    else cb->invoke(this, value);
   }
  }
  hooks->end(this, 0);
 }
}
