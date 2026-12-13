#pragma once
#include "General/Token.h"
#include "Graphics/IMemoryFootprint.h"

namespace Graphics
{
class MemoryFootprintTally;
class RenderStream : public General::Token, public Graphics::IMemoryFootprint
{
  public:
    struct LockState
    {
        unsigned int size;    // +0x00
        unsigned int offset;  // +0x04
        unsigned int flags;   // +0x08
        bool shadowCopyStale; // +0x0C
        LockState()
        {
            shadowCopyStale = true;
            flags = 0;
            offset = 0;
            size = 0;
        }
    };
    int streamFlags;         // +0x08
    LockState lockState;     // +0x0C
    virtual ~RenderStream(); // slot 0 of the table at +4, 0x008699A0
    // Slots 1-6 of the primary table: the same in D3DVertexStream's and D3DIndexStream's vftables, and called on
    // vertex and index streams alike through one RenderStream * (GraphicsDriver::LockBuffer/UnlockBuffer).
    virtual int GetStreamFlags() // slot 1, folded Stub::GetDword_0x8 at 0x007B51E0
    {
        return streamFlags;
    }
    virtual void *Lock(unsigned int offset, unsigned int size, unsigned int flags) = 0; // slot 2
    virtual void Unlock() = 0;                                                          // slot 3
    virtual unsigned int GetSizeInBytes() = 0;                                          // slot 4
    virtual void CollectResourceFootprint(MemoryFootprintTally *) = 0;                  // slot 5
    virtual char *GetShadowCopy() = 0;                                                  // slot 6
    virtual void GetMemoryFootprint(int *a, int *b) = 0;
};
inline RenderStream::~RenderStream()
{
}
} // namespace Graphics
