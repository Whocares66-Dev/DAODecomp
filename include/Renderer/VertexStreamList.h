#pragma once
#include "ECBase/ECDynArray.h"

namespace Renderer
{
// One vertex stream of a batch, 16 bytes POD (no user-declared constructors:
// default-init does 0 stores while value-init VertexStreamEntry() in
// vector::resize(unsigned) 0x004D7340 and ECDynArray(unsigned) 0x00457690
// zero-initializes all 16 bytes). AddStream 0x0053BBE0 builds
// {stream, 0, 0, stride} on its stack and appends it (push_back 0x0087EBD0).
// Names of +0x4 and +0x8 INFERRED.
struct VertexStreamEntry
{
    void *stream;
    union {
        unsigned int number;
        unsigned int offset;
    };
    unsigned int byteOffset;
    unsigned int stride;
};

class VertexStreamList
{
  public:
    // 0x0053BBE0, thiscall with 3 stack arguments (ret 0xC); its own this is
    // unused: the list is the third argument.
    void AddStream(void *stream, unsigned int stride, ECBase::ECDynArray<VertexStreamEntry> *streams);
};
} // namespace Renderer
