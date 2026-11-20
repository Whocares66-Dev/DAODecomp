#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void* __stdcall Realloc(void*, unsigned); void __stdcall Free(void*); }
typedef struct { void* unk0; unsigned unk4; unsigned unk8; void FUN_0096EE80(unsigned); } FUN_0096EE80_Context;
// Resizes the allocation according to its capacity flags.
// FUNCTION: 0x0096EE80
void FUN_0096EE80_Context::FUN_0096EE80(unsigned n) {
 unsigned value = unk8;
 unsigned flags = value >> 30;
 if (flags) {
  if ((unsigned char)(flags >> 1) & 1) { if (n < (value & 0x3fffffff)) return; }
  if ((flags & 1) && !n) return;
 }
 unk8 = (value & 0xc0000000) | n;
 if (!n) { if (unk0) GMemory::Free(unk0); unk0 = 0; }
 else if (unk0) unk0 = GMemory::Realloc(unk0, n * 72);
 else { unsigned size = n * 72; unk0 = GMemory::Alloc(size); memset(unk0, 0, size); }
}


