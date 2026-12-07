#pragma once
#include <string.h>

namespace Renderer
{
class GraphicsCommandRing
{
  public:
    void SkipBytes(unsigned int byteCount);
    // Producer side: write one dword at the cursor and advance it.
    void PushInt(int value)
    {
        *static_cast<int *>(writeCursor) = value;
        writeCursor = static_cast<int *>(writeCursor) + 1;
    }
    void PushFloat(float value)
    {
        *static_cast<float *>(writeCursor) = value;
        writeCursor = static_cast<float *>(writeCursor) + 1;
    }
    void PushBytes(const void *src, unsigned int size)
    {
        memcpy(writeCursor, src, size);
        writeCursor = static_cast<char *>(writeCursor) + size;
    }
    void PushPtr(const void *value)
    {
        *static_cast<const void **>(writeCursor) = value;
        writeCursor = static_cast<const void **>(writeCursor) + 1;
    }
    unsigned int commandBuffer[0x180000]; // 0x600000 bytes of 32-bit words
    void *writeCursor;            // +0x600000
    unsigned int *readCursor;     // +0x600004
    unsigned int *bufferEnd;      // +0x600008, one past commandBuffer
    int freeBytes;                // +0x60000C
    volatile long pendingCommands; // +0x600010
    char pad_600014[0x4];         // +0x600014 to the end, unproven
};
} // namespace Renderer
