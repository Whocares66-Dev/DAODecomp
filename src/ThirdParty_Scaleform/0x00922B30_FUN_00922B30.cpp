#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void* __stdcall Realloc(void*, unsigned); void __stdcall Free(void*); }
typedef struct {
 void* data; unsigned unk4; unsigned flags;
 void FUN_00922B30(unsigned size);
} ArrayData;
// Adjusts the capacity and storage for 48-byte elements.
// FUNCTION: 0x00922B30
void ArrayData::FUN_00922B30(unsigned size) {
 unsigned v = flags;
 unsigned mode = v >> 30;
 if (mode && (((unsigned char)(mode >> 1) & 1) && size < (v & 0x3fffffff) || (mode & 1) && !size)) return;
 flags = (v & 0xc0000000) | size;
 if (!size) { if (data) GMemory::Free(data); data = 0; }
 else if (data) data = GMemory::Realloc(data, size * 48);
 else { unsigned bytes = size * 48; data = GMemory::Alloc(bytes); memset(data, 0, bytes); }
}


