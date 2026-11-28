#pragma once
#include "General/Token.h"
#include "Graphics/IMemoryFootprint.h"

namespace Graphics
{
class BatchMember
{
  public:
    BatchMember();
    ~BatchMember();
    int unk0[3];
};
} // namespace Graphics

namespace Graphics
{
class MemoryFootprintTally;
class Batch : public General::Token, public Graphics::IMemoryFootprint
{
  public:
    virtual ~Batch();                             // slot 0, 0x00870980
    virtual unsigned int vf04();                  /* new slot 1, returns the batch flags (0x10: queued by
                                                     ThreadedGraphicsDriver::DrawBatch) */
    virtual void SetElementCount(unsigned count); /* new slot 2, not yet matched, named after
                                                     D3DDriver::D3DBatch::SetElementCount */
    virtual int vf0C();                           /* new slot 3, not yet matched */
    virtual void SetFirstVertex(unsigned v);      /* new slot 4, not yet matched, named after
                                                     D3DDriver::D3DBatch::SetFirstVertex */
    virtual int GetParam();                       /* new slot 5, not yet matched, named after
                                                     Graphics::MaterialInternalParamTemp::GetParam */
    virtual void vf18();                          /* new slot 6, not yet matched */
    virtual int vf1C();                           /* new slot 7, not yet matched */
    virtual void SetFont(void *font);             /* new slot 8, not yet matched, named after
                                                     Console::Console::SetFont */
    virtual int GetVertexCount();                 /* new slot 9, not yet matched, named after
                                                     D3DDriver::D3DBatchIndex::GetVertexCount */
    virtual void vf28();                          /* new slot 10, not yet matched */
    virtual int GetResourceContext();             /* new slot 11, not yet matched, named after
                                                     Graphics::MaterialObject::GetResourceContext */
    virtual void AddVertexStream(void *stream, unsigned number, unsigned offset, unsigned stride,
                                 bool clear);  /* new slot 12, not yet matched, named after
                                                  D3DDriver::D3DBatch::AddVertexStream */
    virtual void SetIndexStream(void *stream); /* new slot 13: D3DBatchIndex keeps it at +0x6C
                                                  (folded Stub::SetDword_0x6C 0x0089AF90;
                                                  D3DGraphicsDriver::CreateIndexedBatch 0x0086AB90) */
    virtual void CollectResourceFootprint(
        MemoryFootprintTally *tally) = 0; /* new slot 14, pure (0x008E17D6 _purecall in vftable
                                             0x00B2E62C); D3DBatch 0x00870AE0 and D3DBatchIndex
                                             0x00870F20 override it (address library
                                             CollectResourceFootprint, ret 4) */
    Batch(int a, bool b);
    int unk8;                       // +0x8 own, 7 files; also: int typeTag (structs.csv, 1 files)
    Graphics::BatchMember member0C; // +0xC own, 2 files [width from tsv]
    bool indexed;                   // +0x18 own, 2 files
};
} // namespace Graphics
