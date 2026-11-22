#include <intrin.h>
#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
struct RefObj { char* unk0; int unk4, unk8, unkC, unk10, unk14; void FUN_009802B0(); };
struct ValueMethods { void FUN_00983480(const Value*); bool FUN_00984420(GASEnvironment*, Value*); };
void __fastcall FUN_00983480(Value*, void*, const Value*);
class GASValue { public: RefObj** FUN_00983980(RefObj**, GASEnvironment*, int) const; };
struct EnvironmentMethods { bool FUN_0093D7E0(RefObj**, Value*, int, int, int, int); };
class GFxEditTextCharacter { public:
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual GASEnvironment* f23();
 char pad4[0xac]; RefObj* unkB0; Value unkB4;
 void FUN_00928BB0(const char*, unsigned char); bool FUN_00929B70();
};
// Resolves a variable and updates the character text from its value.
// FUNCTION: 0x00929B70
bool GFxEditTextCharacter::FUN_00929B70() {
 if (unkB0->unk14) {
 GASEnvironment* env = f23();
 if (env) {
  int valueStorage[sizeof(Value) / sizeof(int)];
  Value& value = *reinterpret_cast<Value*>(valueStorage); value.type = 0;
  if (((EnvironmentMethods*)env)->FUN_0093D7E0(&unkB0, &value, 0, 0, 0, 0)) {
   if (!((ValueMethods*)&value)->FUN_00984420(env, &unkB4)) {
    ((ValueMethods*)&unkB4)->FUN_00983480(&value);
    RefObj* text;
    ((GASValue*)&value)->FUN_00983980(&text, env, -1);
    FUN_00928BB0(text->unk0, 0);
    RefObj* p = text; int* count = &p->unkC; --*count; _ReadWriteBarrier(); if (*count == 0) p->FUN_009802B0();
    if (value.type >= 5) value.FUN_00983360();
    return true;
   }
  } else FUN_00928BB0("", 0);
  if (value.type >= 5) value.FUN_00983360();
 }
 return false;
 }
 return true;
}



