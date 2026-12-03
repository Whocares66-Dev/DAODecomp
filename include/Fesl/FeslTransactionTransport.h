#pragma once
#include "Fesl/TransactionTransport.h"

namespace Fesl
{

// The FESL transaction transport: the stateless global 0x00BF1DDC (vftable 0x00AE36A8) that 0x00430000 installs as
// the FESL transactor's transactionTransport.
class FeslTransactionTransport : public TransactionTransport
{
  public:
    virtual void vf04(TxnPacket *request, int id);                                     // 0x00425230
    virtual int vf08(TxnPacket *packet);                                               // 0x00425240
    virtual int vf0C(const TxnPacket *packet);                                         // 0x00425250
    virtual bool vf10(int first, int second, int third);                                          // 0x00425280
    virtual FeslUnknown_00431180 *vf14(::ServiceHubImpl *hub, TxnPacket *fields);      // 0x004252C0
    virtual unsigned vf18(const TxnPacket *packet, char isRequest, char isFragmented); // 0x00425420
    virtual bool vf1C(const TxnPacket *packet);                                        // 0x0091FC50 (folded)
    virtual bool vf20(const TxnPacket *packet);                                        // 0x00425450
    virtual int vf24(int value);                                                                  // 0x00425460
    virtual bool vf28(int value);                                                                 // 0x00425490
};

} // namespace Fesl
