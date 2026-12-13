#pragma once
#include "ECBase/ECDynArray.h"

namespace Graphics
{
class RenderStream;
}

namespace Renderer
{
// One vertex stream of a batch, 16 bytes POD (no user-declared constructors:
// default-init does 0 stores while value-init VertexStreamEntry() in
// vector::resize(unsigned) 0x004D7340 and ECDynArray(unsigned) 0x00457690
// zero-initializes all 16 bytes). Physics::DebugLineBatch::AddStream 0x0053BBE0 builds
// {stream, 0, 0, stride} on its stack and appends it (push_back 0x0087EBD0).
// CreateBatch (0x0086A710) forwards the number and byte offset separately to
// D3DBatch::AddVertexStream (0x00871110).
struct VertexStreamEntry
{
    Graphics::RenderStream *stream; // +0x0
    unsigned int number;            // +0x4
    unsigned int byteOffset;        // +0x8
    unsigned int stride;            // +0xC
};
} // namespace Renderer
