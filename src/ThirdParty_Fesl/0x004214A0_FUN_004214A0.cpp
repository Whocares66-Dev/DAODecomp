#include <stdlib.h>
#include <string.h>
#include <stdio.h>
struct FeslAllocator { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void* alloc(unsigned, int); };
extern FeslAllocator* DAT_00C1D9E0;
// Allocates and clears an array with a trailing sentinel.
// FUNCTION: 0x004214A0
void* __stdcall FUN_004214A0(unsigned n) {
 unsigned count = n * 4;
 unsigned size = count + 4;
 if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
 void* p;
 if (DAT_00C1D9E0) p = DAT_00C1D9E0->alloc(size, 0);
 else p = malloc(size);
 memset(p, 0, count);
 ((int*)p)[n] = -1;
 return p;
}
