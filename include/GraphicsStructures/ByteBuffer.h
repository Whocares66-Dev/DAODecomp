#pragma once
#include <stddef.h>
#include "ByteArray.h"

namespace GraphicsStructures
{
// ClusterEntry constructs a ByteBuffer at +0x10 and calls ByteArray::Resize on it.
class ByteBuffer : public ByteArray
{
  public:
    ByteBuffer(size_t size = 0);
    ~ByteBuffer() throw();
};
} // namespace GraphicsStructures
