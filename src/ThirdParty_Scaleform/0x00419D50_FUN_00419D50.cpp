#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
class GArrayStub {
public:
 void* data; unsigned count; unsigned flags;
 GArrayStub() : data(0), count(0), flags(0) {}
 void Assign(const GArrayStub*);
};
struct Buffer { unsigned unk0, unk4, unk8, unkC; void* data; unsigned size, unk18; GArrayStub array; Buffer(const Buffer&); };
// Copies a buffer and its associated array, or initializes an empty buffer.
// FUNCTION: 0x00419D50
Buffer::Buffer(const Buffer& other) {
 if (other.data) {
  data = GMemory::Alloc(other.size);
  if (data) {
   size = other.size;
   unk0 = other.unk0; unk4 = other.unk4; unk8 = other.unk8; unkC = other.unkC; unk18 = other.unk18;
   array.Assign(&other.array);
   memcpy(data, other.data, other.size);
   return;
  }
 }
 unk0 = 0; unkC = 0; unk8 = 0; unk4 = 0; data = 0; size = 0; unk18 = 1;
 GArrayStub* a = &array; unsigned flags = a->flags;
 a->count = 0;
 unsigned mode = flags >> 30;
 unsigned char high = (unsigned char)(mode >> 1);
 if (mode == 0 || (((high & 1) == 0 || (flags & 0x3fffffff) <= 0) && (mode & 1) == 0)) {
  a->flags = flags & 0xc0000000;
  if (a->data) GMemory::Free(a->data);
  a->data = 0;
 }
}

