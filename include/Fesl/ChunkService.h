#pragma once
#include "Fesl/HubService.h"

class ServiceHubImpl;

namespace Fesl
{

class TxnPacket;

// The chunk service has primary table 0x00AE39E4 and secondary table
// 0x00AE39D4. Its constructor registers GetNextChunk and ExpireAllChunks.
class ChunkService : public TxnService, public HubService
{
  public:
    explicit ChunkService(::ServiceHubImpl *hub) throw(); // 0x00426DE0
    virtual int vf00();                                   // Folded service selector.
    virtual LegacyCommand *vf04(TxnPacket *fields);       // 0x00426E50
    virtual __forceinline ~ChunkService()
    {
    }
    virtual void FUN_00426F00(TxnPacket *fields); // 0x00426F00
    virtual void FUN_00426F30(TxnPacket *fields); // 0x00426F30
};

typedef char FeslUnknown_00426DE0_size[sizeof(ChunkService) == 0xC ? 1 : -1];

} // namespace Fesl
