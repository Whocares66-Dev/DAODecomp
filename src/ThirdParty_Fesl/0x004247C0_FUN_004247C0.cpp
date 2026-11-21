#include <stddef.h>
#include <string.h>
struct FeslObject2 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual unsigned f12(); };
struct FeslObject1 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual FeslObject2* f5(); };
extern FeslObject1* DAT_00C1DA08;
struct Node { unsigned unk0; int unk4; Node* next; };
struct FeslBlockList { int pad0[3]; unsigned unkC; unsigned unk10; int unk14; int pad18[2]; int unk20; int pad24[3]; int unk30; Node* unk34; int unk38; void FUN_0041FA20(size_t); unsigned FUN_0041F9C0(unsigned, unsigned); };
struct FeslObject : FeslBlockList { int FUN_004244D0(unsigned, unsigned); void FUN_004247C0(char*, unsigned char*, int); };

void __fastcall FUN_0041FB30(int*);
namespace DirtySDK { int TagFieldSetBinary(unsigned, unsigned, unsigned, unsigned char*, int); }
// Writes binary data to a tag field, growing the block as needed.
// FUNCTION: 0x004247C0
void FeslObject::FUN_004247C0(char* name, unsigned char* bytes, int count) {
 if (!unk30 && unk38) {
  int result = DirtySDK::TagFieldSetBinary(unkC, unk10, (unsigned)name, bytes, count);
  if (result < 0) { unk20 = -100; return; }
  unk14 = result; return;
 }
 unsigned size = strlen(name) + count + 32;
 int offset = FUN_004244D0(size, (unsigned)name);
 int result = DirtySDK::TagFieldSetBinary(unkC, unk10, (unsigned)name, bytes, count);
 if (result < 0) {
  unsigned blocksize = FUN_0041F9C0(offset, size);
  while (result < 0) {
   FUN_0041FA20(blocksize);
   result = DirtySDK::TagFieldSetBinary(unkC, unk10, (unsigned)name, bytes, count);
   if (result < 0) {
   FUN_0041FB30((int*)this);
   blocksize += DAT_00C1DA08->f5()->f12();
   }
  }
 }
 unk14 += result - unk34->unk4;
 unk34->unk4 = result;
}


