#pragma once
#include "Fesl/TransactionTransport.h"

namespace Fesl
{

// The theater transaction transport: the stateless global 0x00BF1DE0 (vftable 0x00AE2770) that 0x00430100 installs
// as the theater transactor's transactionTransport. 0x00BF1DE4 (vftable 0x00AE279C) is its sibling.
class TheaterTransactionTransport : public TransactionTransport
{
  public:
    virtual void vf04(TxnPacket *request, int id);                                     // 0x004254C0
    virtual int vf08(TxnPacket *packet);                                               // 0x00420A30
    virtual int vf0C(const TxnPacket *packet);                                         // 0x00420A60
    virtual TxnService *vf14(::ServiceHubImpl *hub, TxnPacket *fields);                // 0x00420A70
    virtual unsigned vf18(const TxnPacket *packet, char isRequest, char isFragmented); // 0x00420A80
    virtual bool vf1C(const TxnPacket *packet);                                        // 0x0091FC50 (folded)
};

} // namespace Fesl
