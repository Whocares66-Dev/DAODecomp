#pragma once
#include <stddef.h>
#include "Core/PointerArray.h"

namespace GraphicsStructures
{
class ByteBuffer : public Core::PointerArray
{
  public:
    ByteBuffer(size_t size = 0);
    ~ByteBuffer() throw();
};
} // namespace GraphicsStructures
