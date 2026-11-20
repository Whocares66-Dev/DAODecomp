#include <stdlib.h>
extern "C" int __cdecl printf(const char*, ...);
struct FeslNode { int unk0, unk4; FeslNode* unk8; };
struct FeslAllocator {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
 virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
 virtual void Free(void*, int);
};
extern FeslAllocator* DAT_00c1d9e0;
// Frees every linked node in each bucket and clears the bucket.
// FUNCTION: 0x00421420
void __stdcall FUN_00421420(FeslNode** buckets, unsigned count) {
 for (unsigned i = 0; i < count; ++i) {
  FeslNode* node = buckets[i];
  while (node) {
   FeslNode* current = node;
   node = node->unk8;
   if (!DAT_00c1d9e0) printf("no FESL allocator defined\n");
   if (DAT_00c1d9e0) DAT_00c1d9e0->Free(current, 0);
   else free(current);
  }
  buckets[i] = 0;
 }
}

