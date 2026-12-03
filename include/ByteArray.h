#pragma once
// ByteArray: a growable array of bytes, FixedArray<unsigned char>
// (Core::PointerArray's two words, data at +0, size at +4: Resize 0x00666E70
// reads and writes exactly these). Resize allocates `count` zeroed bytes,
// copies min(count, size) of the old ones, frees the old block and stores the
// new pointer and count; count 0 frees the array (Core::PointerArray::Free).
// No virtual functions, no member of its own; size 8 follows from the base, no
// allocation proves it, so no size assert.
#include "FixedArray.h"

// The byte instance's constructor is inline: ByteBuffer::ByteBuffer 0x0057CBE0
// is its body (count zeroed bytes), with no unwind entry, so all the work is in
// the FixedArray base's own constructor.
template <> inline FixedArray<unsigned char>::FixedArray(unsigned int count)
{
    data = 0;
    this->count = count;
    if (count > 0)
    {
        data = new unsigned char[count]();
    }
}

class ByteArray : public FixedArray<unsigned char>
{
  public:
    ByteArray(unsigned int count = 0) : FixedArray<unsigned char>(count)
    {
    }
    void Resize(unsigned int count); // 0x00666E70, ret 4
};
