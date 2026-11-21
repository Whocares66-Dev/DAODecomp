#include <stdlib.h>
extern "C" int __cdecl printf(const char*, ...);
void* __stdcall FUN_004214A0(unsigned);
struct FeslAllocator {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
 virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
 virtual void Release(void*, int);
};
extern FeslAllocator* DAT_00C1D9E0;
struct Node { unsigned hash; int unk4; Node* next; };
struct FeslTable {
 int unk0; Node** buckets; unsigned count;
 void FUN_004259F0(unsigned);
};
// Rehashes the bucket chains and releases the old bucket array.
// FUNCTION: 0x004259F0
void FeslTable::FUN_004259F0(unsigned n) {
 Node** newBuckets = (Node**)FUN_004214A0(n);
 for (unsigned i = 0; i < count; ++i) {
  while (Node* node = buckets[i]) {
   unsigned index = node->hash % n;
   buckets[i] = node->next;
   node->next = newBuckets[index];
   newBuckets[index] = node;
  }
 }
 Node** old = buckets;
 if (count > 1) {
  if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
  if (DAT_00C1D9E0) DAT_00C1D9E0->Release(old, 0);
  else free(old);
 }
 count = n;
 buckets = newBuckets;
}
