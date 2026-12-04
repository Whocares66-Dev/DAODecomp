#pragma once

namespace Renderer
{
class GraphicsCommandRing
{
  public:
    void SkipBytes(unsigned int byteCount);
    char commandBuffer[0x600000];
    void *writeCursor;            // +0x600000
    void *readCursor;             // +0x600004
    char *bufferEnd;              // +0x600008, one past commandBuffer
    int freeBytes;                // +0x60000C
    volatile int pendingCommands; // +0x600010
    char pad_600014[0x4];         // +0x600014 to the end, unproven
};
} // namespace Renderer
