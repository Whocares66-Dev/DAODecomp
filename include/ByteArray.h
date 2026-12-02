#pragma once
// ByteArray: a growable array of bytes, ECBase::ECStaticArray<unsigned char>
// (Core::PointerArray's two words, data at +0, size at +4: Resize 0x00666E70
// reads and writes exactly these). Resize allocates `count` zeroed bytes,
// copies min(count, size) of the old ones, frees the old block and stores the
// new pointer and count; count 0 frees the array (Core::PointerArray::Free).
// No virtual functions, no member of its own; size 8 follows from the base, no
// allocation proves it, so no size assert.
#include "ECBase/ECStaticArray.h"

class ByteArray : public ECBase::ECStaticArray<unsigned char>
{
  public:
    void Resize(unsigned int count); // 0x00666E70, ret 4
};
