#include <string.h>

class GImageBase { public: int pad[3]; static int __stdcall GetBytesPerPixel(int format); };

namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
class GArrayStub {
public:
 void* data; unsigned count; unsigned flags;
 GArrayStub() : data(0), count(0), flags(0) {}
 void Assign(const GArrayStub*);
};
struct Buffer { unsigned unk0, unk4, unk8, unkC; void* data; unsigned size, unk18; GArrayStub array; Buffer(const Buffer&); };
// Copies a buffer and its associated array, or initializes an empty buffer.

// From src/ThirdParty_Scaleform/0x00419310_GImageBase_GetBytesPerPixel.cpp
// FUNCTION: 0x00419310
int __stdcall GImageBase::GetBytesPerPixel(int format)
{
    switch (format) {
    case 8:
    case 9:
    case 100:
        return 1;
    case 1:
        return 4;
    case 2:
        return 3;
    default:
        return 0;
    }
}

// From src/ThirdParty_Scaleform/0x00419D50_FUN_00419D50.cpp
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
