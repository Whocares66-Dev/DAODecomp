#include <string.h>
#include <stddef.h>
struct FeslObject2 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual unsigned f12(); };
struct FeslObject1 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual FeslObject2* f5(); };
extern FeslObject1* DAT_00C1DA08;
struct Node { int size; int used; };
struct FeslBlockList { void FUN_0041FA20(size_t); };
void __fastcall FUN_0041FB30(int*);
namespace DirtySDK { int __cdecl TagFieldSetString(void*, int, const char*, const char*); }
struct FeslObject {
 char pad0[12]; void* unkC; int unk10; int unk14; char pad18[8]; int unk20; char pad24[12]; int unk30; Node* unk34; int unk38;
 unsigned FUN_0041F9C0(unsigned, unsigned);
 int FUN_004244D0(unsigned, unsigned);
 void FUN_00424690(const char*, const char*);
};
// Writes a string field, growing the backing block as needed.
// FUNCTION: 0x00424690
void FeslObject::FUN_00424690(const char* key, const char* value) {
 if (!unk30 && unk38) {
  int n = DirtySDK::TagFieldSetString(unkC, unk10, key, value);
  if (n < 0) unk20 = -100; else unk14 = n;
  return;
 }
 if (!key) { unk20 = 21; return; }
 unsigned size = value ? strlen(value) : strlen(key) + 32;
 int offset = FUN_004244D0(size, (unsigned)key);
 int n = DirtySDK::TagFieldSetString(unkC, unk34->size, key, value ? value : "");
 if (n < 0) {
  unsigned grow = FUN_0041F9C0(offset, size);
  do {
   ((FeslBlockList*)this)->FUN_0041FA20(grow);
   n = DirtySDK::TagFieldSetString(unkC, unk34->size, key, value ? value : "");
   if (n >= 0) break;
   FUN_0041FB30((int*)this);
   grow += DAT_00C1DA08->f5()->f12();
  } while (true);
 }
 unk14 += n - unk34->used;
 unk34->used = n;
}
