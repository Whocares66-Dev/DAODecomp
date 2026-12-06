#pragma once

class TransactorImpl;

namespace Fesl
{

class TxnPacket;
struct LegacyCommand;

// Account-service interface at 0x00AE4B7C. The complete service has
// two instances of this base, with adjustor thunks in its secondary table.
class TxnService
{
  public:
    TxnService()
    {
    }
    virtual ::TransactorImpl *vf00() = 0;
    virtual LegacyCommand *vf04(TxnPacket *fields) = 0;
    virtual __forceinline ~TxnService()
    {
    } // 0x00431180, scalar deleting destructor
};

typedef char TxnService_size[sizeof(TxnService) == 4 ? 1 : -1];

} // namespace Fesl
