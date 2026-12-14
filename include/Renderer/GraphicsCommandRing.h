#pragma once
#include <string.h>

namespace Renderer
{
// Command ids written by Renderer::ThreadedGraphicsDriver (one per recorded call).
enum GraphicsCommandId
{
    CmdBeginScene = 0,
    CmdEndScene = 1,
    CmdPresent = 2,
    CmdClear = 3,
    CmdSetScissorRect = 4,
    CmdUnbindRenderTarget = 5,
    CmdBindSwapSurface = 6,
    CmdPresentSurface = 7,
    CmdPresentSurfaceRect = 8,
    CmdSetRenderTargetTexture = 9,
    CmdApplyViewport = 10,
    CmdSetVertexShader = 11,
    CmdSetPixelShader = 12,
    CmdSetRenderState = 13,
    CmdSetSamplerState = 14,
    CmdSetTexture = 15,
    CmdCopyBackBufferToSurface = 16,
    CmdDrawBatch = 17,
    CmdDrawBatchRange = 18,
    CmdSetClearColor = 19,
    CmdSetClearDepth = 20,
    CmdSetClearStencil = 21,
    CmdSetShaderParameterData = 22,
    CmdSetShaderConstants = 23,
    CmdSetShaderParameterFloat4 = 24,
    CmdDestroySwapChain = 25,
    CmdDestroyViewport = 26,
    CmdDestroyStream = 27,
    CmdDestroyBatch = 28,
    CmdDestroyShader = 29,
    CmdDestroyTexture = 30,
    CmdDestroyRenderTarget = 31,
    CmdDestroyFontGlyphBatch = 32,
    CmdStretchRect = 33,
    CmdSetShaderParameterBool = 34,
    CmdDrawBatchIndexedRange = 35,
    CmdSetGammaRamp = 36,
    CmdUploadTextureLevel = 37,
    CmdUnlockBuffer = 38,
    CmdSaveToFile = 39,
    CmdSaveToFileOther = 40,
};

class GraphicsCommandRing
{
  public:
    void Reserve(int bytes);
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
    void *writeCursor;                    // +0x600000
    unsigned int *readCursor;             // +0x600004
    unsigned int *bufferEnd;              // +0x600008, one past commandBuffer
    int freeBytes;                        // +0x60000C
    volatile long pendingCommands;        // +0x600010
    char pad_600014[0x4];                 // +0x600014 to the end, unproven
};
} // namespace Renderer
