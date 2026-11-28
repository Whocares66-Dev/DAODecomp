#pragma once

namespace Renderer
{
class GraphicsCommandRing
{
  public:
    void SkipBytes(unsigned int byteCount);
    char commandBuffer[0x600000];
    void *writeCursor;            // +0x600000 used, 31 files; also: unsigned int*
                                  // writeCursor (used, 2 files), int* writeCursor (used, 2
                                  // files), void** writeCursor (used, 2 files)
    void *readCursor;             // +0x600004 own, 1 files [type?]; also: int unk600004
                                  // (used, 3 files), unsigned writeCursor (used, 2 files),
                                  // unsigned int unk600004 (used, 2 files)
    char *bufferEnd;              // +0x600008, one past commandBuffer
    int freeBytes;                // +0x60000C used, 36 files; also: unsigned freeBytes (used, 2
                                  // files), unsigned int freeBytes (used, 1 files), LONG
                                  // freeBytes (used, 1 files)
    volatile int pendingCommands; // +0x600010 used, 25 files; also: long pendingCommands
                                  // (used, 6 files), LONG pendingCommands (used, 5 files),
                                  // volatile int pendingCommands (used, 2 files)
    char pad_600014[0x4];         // +0x600014 to the end, unproven
};
} // namespace Renderer
