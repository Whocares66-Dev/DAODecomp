#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void* __stdcall Realloc(void*, unsigned); void __stdcall Free(void*); }
struct GArrayData {
 void* data; unsigned unk4; unsigned unk8;
 void FUN_00922BC0(unsigned count);
};
// Resizes the allocation of 36-byte elements subject to its capacity flags.
// FUNCTION: 0x00922BC0
void GArrayData::FUN_00922BC0(unsigned count) {
 unsigned flags = unk8 >> 30;
 if (flags && (((unsigned char)(flags >> 1) & 1) && count < (unk8 & 0x3fffffff) || (flags & 1) && !count)) return;
 unk8 = (unk8 & 0xc0000000) | count;
 if (!count) {
  if (data) GMemory::Free(data);
  data = 0;
 } else if (data) {
  data = GMemory::Realloc(data, count * 36);
 } else {
  unsigned size = count * 36;
  data = GMemory::Alloc(size);
  memset(data, 0, size);
 }
}

