#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void* __stdcall Realloc(void*, unsigned); void __stdcall Free(void*); }
__forceinline bool HasFlag(unsigned v, unsigned bit) { return ((v >> bit) & 1) ? true : false; }
typedef struct { void* data; unsigned unk4; unsigned unk8; void FUN_009D0D60(unsigned); } Unnamed;
// Adjusts storage capacity, allocating, resizing, or freeing its buffer.
// FUNCTION: 0x009D0D60
void Unnamed::FUN_009D0D60(unsigned n) {
 unsigned flags = unk8 >> 30;
 if (flags && ((HasFlag(flags, 1) && n < (unk8 & 0x3fffffff)) || (HasFlag(flags, 0) && !n))) return;
 unk8 = (unk8 & 0xc0000000) | n;
 if (!n) { if (data) GMemory::Free(data); data = 0; return; }

 if (data) { data = GMemory::Realloc(data, n * 0x54); return; }
 data = GMemory::Alloc(n * 0x54);
 memset(data, 0, n * 0x54);
}



