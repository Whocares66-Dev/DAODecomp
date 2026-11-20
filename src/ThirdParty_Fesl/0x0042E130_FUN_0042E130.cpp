#include <stdlib.h>
extern "C" int __cdecl printf(const char*, ...);
struct FeslAllocator;
struct FeslAllocatorVtable { void* slots[7]; void* (__thiscall *allocate)(FeslAllocator*, unsigned, int); };
struct FeslAllocator { FeslAllocatorVtable* vtable; };
struct FeslObject { char data[0x274]; FeslObject* FUN_00429830(); };
extern FeslAllocator* DAT_00C1D9E0;
extern FeslObject* DAT_00C1DA08;
// Initializes the global FESL object using the configured allocator.
// FUNCTION: 0x0042E130
void FUN_0042E130() {
 if (!DAT_00C1DA08) {
  if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
  void* p;
  if (DAT_00C1D9E0) p = DAT_00C1D9E0->vtable->allocate(DAT_00C1D9E0, 0x274, 0);
  else p = malloc(0x274);
  if (p) DAT_00C1DA08 = ((FeslObject*)p)->FUN_00429830();
  else DAT_00C1DA08 = 0;
 }
}
