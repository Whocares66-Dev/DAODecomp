#include <stddef.h>
#include <string.h>
struct FeslConfig { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual unsigned f30(); };
struct FeslService { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual FeslConfig* f14(); };
extern FeslService* DAT_00C1DA08;
struct Node { unsigned size; unsigned used; Node* next; };
struct FeslBuffer;
void __fastcall FUN_0041FA90(FeslBuffer*, void*, unsigned);
unsigned __stdcall FUN_0041F9C0(unsigned, unsigned);
struct FeslBlockList {
 int pad0[3]; char* unk0C; unsigned unk10; unsigned unk14; int pad18[2]; int unk20; int pad24[3]; Node* unk30; Node* unk34; int unk38;
 void FUN_0041FA20(size_t);
 void FUN_0041FA90(unsigned);
 unsigned FUN_0041F9C0(unsigned, unsigned);
 void FUN_0041FCF0(const void*, unsigned);
};
// Copies data into the current buffer, allocating a block when necessary.
// FUNCTION: 0x0041FCF0
void FeslBlockList::FUN_0041FCF0(const void* src, unsigned size) {
 if (!unk30 && unk38) {
  if (unk10 - unk14 < size) { unk20 = -100; return; }
  memcpy(unk0C + unk14, src, size);
  unk14 = strlen(unk0C);
  return;
 }
 unsigned n = 0;
 if (!unk38) {
  n = DAT_00C1DA08->f14()->f30();
  if (size > n) n = DAT_00C1DA08->f14()->f30() * (size / n + 1);
  FUN_0041FA90(n);
 }
 if (unk34->size - unk34->used < size) FUN_0041FA20(FUN_0041F9C0(n, size));
 memcpy(unk0C, src, size);
 unk14 += size - unk34->used;
 unk34->used = size;
}

