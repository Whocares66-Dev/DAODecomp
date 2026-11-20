#include <stddef.h>
struct FeslObject2 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual unsigned f12(); };
struct FeslObject1 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual FeslObject2* f5(); };
extern FeslObject1* DAT_00C1DA08;
struct FeslBlockList { void FUN_0041FA20(size_t); };
struct Node { int size; int used; Node* next; };
namespace DirtySDK { int __cdecl TagFieldSetNumber(void*, int, unsigned, unsigned); }
struct FeslObject {
 char pad0[0xc]; void* unkC; int unk10; int unk14; char pad18[8]; int unk20; char pad24[12]; int unk30; Node* unk34; int unk38;
 int FUN_004244D0(unsigned, unsigned);
 void FUN_00424580(unsigned, unsigned);
};
// Writes a number to the current block, growing it if needed.
// FUNCTION: 0x00424580
void FeslObject::FUN_00424580(unsigned a, unsigned b) {
 if (!unk30 && unk38) {
  int result = DirtySDK::TagFieldSetNumber(unkC, unk10, a, b);
  if (result < 0) { unk20 = -100; return; }
  unk14 = result;
  return;
 }
 FUN_004244D0(4, a);
 int result = DirtySDK::TagFieldSetNumber(unkC, unk34->size, a, b);
 if (result < 0) {
  ((FeslBlockList*)this)->FUN_0041FA20(DAT_00C1DA08->f5()->f12());
  result = DirtySDK::TagFieldSetNumber(unkC, unk34->size, a, b);
 }
 unk14 += result - unk34->used;
 unk34->used = result;
}
