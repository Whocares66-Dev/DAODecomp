#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void* __stdcall Realloc(void*, unsigned); void __stdcall Free(void*); }
struct Data { void* ptr; unsigned unk4; unsigned unk8; };
// Resizes an array of 28-byte entries while respecting its capacity flags.
// FUNCTION: 0x00972A10
void __fastcall FUN_00972A10(Data* self, void*, unsigned n) {
 unsigned value = self->unk8;
 unsigned flags = value >> 30;
 if (flags) {
  if (((unsigned char)(flags >> 1) & 1) != 0) { if (n < (value & 0x3fffffff)) return; }
  if ((flags & 1) && !n) return;
 }
 self->unk8 = (value & 0xc0000000) | n;
 if (!n) { if (self->ptr) GMemory::Free(self->ptr); self->ptr = 0; return; }
 if (self->ptr) { self->ptr = GMemory::Realloc(self->ptr,n*28); return; }
 unsigned size = n*28;
 self->ptr = GMemory::Alloc(size);
 memset(self->ptr,0,size);
}



