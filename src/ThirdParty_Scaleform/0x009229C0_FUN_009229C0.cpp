#include <stddef.h>
#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void* __stdcall Realloc(void*, unsigned); void __stdcall Free(void*); }
class GFxArrayData { public: void* data; unsigned unk4; unsigned unk8; void FUN_009229C0(unsigned); };
// Resizes the allocated array according to its capacity flags.
// FUNCTION: 0x009229C0
void GFxArrayData::FUN_009229C0(unsigned n) {
 unsigned mode = unk8 >> 30;
 if (mode) {
  if ((unsigned char)(mode >> 1) & 1) { if (n < (unk8 & 0x3fffffff)) return; }
  if ((mode & 1) && !n) return;
 }
 unk8 = (unk8 & 0xc0000000) | n;
 if (!n) { if (data) GMemory::Free(data); data = 0; return; }
 if (data) { data = GMemory::Realloc(data, n << 4); return; }
 unsigned bytes = n << 4;
 data = GMemory::Alloc(bytes);
 memset(data, 0, bytes);
}


