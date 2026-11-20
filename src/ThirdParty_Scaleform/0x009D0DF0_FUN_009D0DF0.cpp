#include <string.h>
class GMemory { public: static void* __stdcall Alloc(unsigned); static void* __stdcall Realloc(void*, unsigned); static void __stdcall Free(void*); };
class FUN_009D0DF0_Class { public: void* data; unsigned unk4; unsigned unk8; void FUN_009D0DF0(unsigned); };
// Resizes the allocation in units of 0x150 bytes, subject to its flags.
// FUNCTION: 0x009D0DF0
void FUN_009D0DF0_Class::FUN_009D0DF0(unsigned count) {
 unsigned n = count;
 unsigned flags = unk8 >> 30;
 if (flags) {
  if (((unsigned char)(flags >> 1) & 1) != 0) { if (n < (unk8 & 0x3fffffff)) return; }
  if (flags & 1) { if (!n) return; }
 }
 unk8 = (unk8 & 0xc0000000) | n;
 if (!n) { if (data) GMemory::Free(data); data = 0; return; }
 n *= 0x150;
 if (data) data = GMemory::Realloc(data, n);
 else { data = GMemory::Alloc(n); memset(data, 0, count * 0x150); }
}
