#pragma once
#include "General/Token.h"
#include "Graphics/IMemoryFootprint.h"
#include "Graphics/VertexStreamMask.h"
namespace Graphics { class RenderStream; }
namespace Graphics { class IndexRenderStream; }

namespace Graphics
{
class MemoryFootprintTally;
class Batch : public General::Token, public Graphics::IMemoryFootprint
{
  public:
    virtual ~Batch();                             // slot 0, 0x00870980
    virtual unsigned int GetFlags();              // slot 1, 0x10 selects queued range draws
    virtual void SetElementCount(unsigned count); /* new slot 2, not yet matched, named after
                                                     D3DDriver::D3DBatch::SetElementCount */
    virtual int GetPrimitiveCount()               // slot 3: folded return zero 0x004137B0
    {
        return 0;
    }
    virtual void SetFirstVertex(unsigned v);            /* new slot 4, not yet matched, named after
                                                           D3DDriver::D3DBatch::SetFirstVertex */
    virtual int GetParam();                             /* new slot 5, not yet matched, named after
                                                           Graphics::MaterialInternalParamTemp::GetParam */
    virtual void SetStartIndex(unsigned int index);     // slot 6
    virtual int GetStartIndex();                        // slot 7
    virtual void SetVertexCount(unsigned int count);    // slot 8, FillSplats passes the pool vertex count
    virtual int GetVertexCount();                       /* new slot 9, not yet matched, named after
                                                           D3DDriver::D3DBatchIndex::GetVertexCount */
    virtual void SetMinVertexIndex(unsigned int index); // slot 10
    virtual int GetResourceContext();                   /* new slot 11, not yet matched, named after
                                                           Graphics::MaterialObject::GetResourceContext */
    virtual void AddVertexStream(void *stream, int number, int offset, int stride,
                                 bool clear);  /* new slot 12, not yet matched, named after
                                                  D3DDriver::D3DBatch::AddVertexStream */
    virtual void SetIndexStream(Graphics::RenderStream *stream); /* new slot 13: D3DBatchIndex keeps it at +0x6C
                                                  (folded set dword 0x6C 0x0089AF90;
                                                  D3DGraphicsDriver::CreateIndexedBatch 0x0086AB90) */
    virtual void CollectResourceFootprint(
        MemoryFootprintTally *tally) = 0; /* new slot 14, pure (0x008E17D6 _purecall in vftable
                                             0x00B2E62C); D3DBatch 0x00870AE0 and D3DBatchIndex
                                             0x00870F20 override it (address library
                                             CollectResourceFootprint, ret 4) */
    Batch(int flags, bool indexed);
    int flags;                                   // +0x8
    Graphics::VertexStreamMask vertexStreamMask; // +0xC
    bool indexed;                                // +0x18
};
} // namespace Graphics
