#pragma once
#include "General/Token.h"
#include "Graphics/IMemoryFootprint.h"

namespace Graphics
{
class MemoryFootprintTally;
class RenderStream : public General::Token, public Graphics::IMemoryFootprint
{
  public:
    struct Triple
    {
        int a, b, c;
        bool flag;
        Triple()
        {
            flag = true;
            c = 0;
            b = 0;
            a = 0;
        }
    };
    int unk4;
    Triple t;
    virtual ~RenderStream(); // slot 0 of the table at +4, 0x008699A0
    // Slots 1-6 of the primary table: the same in D3DVertexStream's and D3DIndexStream's vftables, and called on
    // vertex and index streams alike through one RenderStream * (GraphicsDriver::LockBuffer/UnlockBuffer).
    virtual int GetStreamFlags() // slot 1, folded Stub::GetDword_0x8 at 0x007B51E0
    {
        return unk4;
    }
    virtual void *Lock(unsigned int, unsigned int, unsigned int) = 0;  // slot 2
    virtual void Unlock() = 0;                                         // slot 3
    virtual unsigned int GetSizeInBytes() = 0;                         // slot 4
    virtual void CollectResourceFootprint(MemoryFootprintTally *) = 0; // slot 5
    virtual char *GetShadowCopy() = 0;                                 // slot 6
    virtual void GetMemoryFootprint(int *a, int *b) = 0;
};
__forceinline RenderStream::~RenderStream()
{
}
class __declspec(novtable) RenderStream;
} // namespace Graphics
