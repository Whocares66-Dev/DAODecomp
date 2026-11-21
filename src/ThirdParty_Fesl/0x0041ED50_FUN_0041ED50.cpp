#include <string.h>
#include <stdio.h>
struct Allocator {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
 virtual void f4(); virtual void f5(); virtual void f6();
 virtual void* alloc(unsigned, int); virtual void free(void*, int);
};
extern Allocator* DAT_00C1D9E0;
struct FeslData { int unk0; char** unk4; unsigned unk8; };
// Copies a list of strings into a single allocated buffer.
// FUNCTION: 0x0041ED50
void __fastcall FUN_0041ED50(FeslData* self, void*, const char** strings, unsigned count) {
 unsigned i = 0;
 if (self->unk4 && count != self->unk8) {
  if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
  DAT_00C1D9E0->free(self->unk4, 0);
  self->unk4 = 0;
 }
 if (strings && count > 0) {
  if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
  self->unk4 = (char**)DAT_00C1D9E0->alloc(count * 0x44, 0);
  if (count > 0) {

  for (i = 0; i < count; ++i) {
   self->unk4[i] = (char*)self->unk4 + count * 4 + i * 0x40;
   const char* src = strings[i];
   char* dst = self->unk4[i];
   if (!src) *dst = 0;
   else strncpy(dst, src, 0x40);
  }
  }
 } else self->unk4 = 0;
 self->unk8 = count;
}


