#include "GFxState.h"  // verified class header (tools/adopt.py)
struct GFxInterface {
 virtual void f0();
 virtual void f1();
 virtual void Release(int);
 virtual void f3();
 virtual void f4();
 virtual bool f5(int, int*);
};
struct Pair { GFxInterface* object; int value; };
struct GFxSource { virtual void f0(); virtual Pair* Get(Pair*); char pad[0x18]; Pair pair; };
struct EntryValue { int flag; GFxSource* source; };
// Retrieves a pair and invokes its interface when both operands are valid.
// FUNCTION: 0x0090B110
bool __fastcall FUN_0090B110(EntryValue* self, void*, int* arg) {
 if (!self->flag) {
  Pair local;
  Pair* pair = self->source->Get(&local);
  bool result;
  if (pair->object && *arg) result = pair->object->f5(pair->value, arg);
  else result = false;
  if (local.object) local.object->Release(local.value);
  return result;
 }
 Pair* pair = &self->source->pair;
 if (pair->object && *arg) return pair->object->f5(pair->value, arg);
 return false;
}


