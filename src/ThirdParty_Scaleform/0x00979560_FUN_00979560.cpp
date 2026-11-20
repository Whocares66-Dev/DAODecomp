#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void* __stdcall Realloc(void*, unsigned); void __stdcall Free(void*); }
struct GFxArrayData { void* data; unsigned unk4; unsigned capacity; void FUN_00979560(unsigned); };
// Resizes the allocation according to the capacity flags.
// FUNCTION: 0x00979560
void GFxArrayData::FUN_00979560(unsigned n) {
 unsigned flags = capacity >> 30;
 if (flags) {
  if ((unsigned char)(flags >> 1) & 1) { if (n < (capacity & 0x3fffffff)) return; }
  if ((flags & 1) && !n) return;
 }
 capacity = (capacity & 0xc0000000) | n;
 if (!n) { if (data) GMemory::Free(data); data = 0; }
 else if (data) data = GMemory::Realloc(data, n * 40);
 else { unsigned size = n * 40; data = GMemory::Alloc(size); memset(data, 0, size); }
}

