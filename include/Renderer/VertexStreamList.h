#pragma once
#include "ECBase/ECDynArray.h"

namespace Renderer
{
// One vertex stream of a batch, 16 bytes (the default constructor leaves it
// unwritten; the two-argument one fills {stream, 0, 0, stride}): AddStream
// 0x0053BBE0 builds {stream, 0, 0, stride} on its stack and appends it
// (push_back 0x0087EBD0). The array's count constructor is the folded
// ECDynArray<16-byte POD>(unsigned) 0x00457690 (resize with a zeroed element).
// Names of +0x4 and +0x8 INFERRED.
struct VertexStreamEntry
{
    VertexStreamEntry()
    {
    }
    // SpeedTreeLibrary::BuildSharedMesh 0x00537150 binds a reference to one made
    // so: a temporary, sharing its frame slot with the early return's pointer
    VertexStreamEntry(void *vertexStream, unsigned int vertexStride)
        : stream(vertexStream), offset(0), unk8(0), stride(vertexStride)
    {
    }
    void *stream;
    union {
        unsigned int number;
        unsigned int offset;
    };
    union {
        unsigned int byteOffset;
        unsigned int unk8;
    };
    unsigned int stride;
};

class VertexStreamList
{
  public:
    // 0x0053BBE0, thiscall with 3 stack arguments (ret 0xC); its own this is
    // unused: the list is the third argument.
    void AddStream(unsigned int stream, unsigned int stride, void *streams);
};
} // namespace Renderer
