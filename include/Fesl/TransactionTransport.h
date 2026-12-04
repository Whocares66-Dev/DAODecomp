#pragma once

class ServiceHubImpl;

namespace Fesl
{

class TxnPacket;
class TxnService;

// Abstract interface, vftable 0x00AE1BD4.
class TransactionTransport
{
  public:
    virtual ~TransactionTransport();                                        // 0x0041E290 (scalar deleting)
    virtual void vf04(TxnPacket *request, int id) = 0;                      // called by 0x004250D0, 0x004305B0
    virtual int vf08(TxnPacket *packet) = 0;                                // the packet's transaction id (0x00430D70)
    virtual int vf0C(const TxnPacket *packet) = 0;                          // the packet's status (0x00430D70)
    virtual bool vf10(TxnPacket *fields, char *out, int size);              // 0x004137D0 (folded)
    virtual TxnService *vf14(::ServiceHubImpl *hub, TxnPacket *fields) = 0; // service for a TXN
    virtual unsigned vf18(const TxnPacket *packet, char isRequest, char isFragmented) = 0;
    virtual bool vf1C(const TxnPacket *packet) = 0; // 0x00430D70: true routes an inbound reply as unsolicited
    virtual bool vf20(const TxnPacket *packet);     // 0x0091FC50 (folded); 0x00430D70: true = unsolicited push
    virtual int vf24(TxnPacket *packet);            // 0x009BD510 (folded)
    virtual bool vf28(const TxnPacket *packet);     // 0x0091FC50 (folded)
};

} // namespace Fesl
