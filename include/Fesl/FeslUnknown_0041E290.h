#pragma once

class ServiceHubImpl;

namespace Fesl
{

class FeslUnknown_0041F960;
class FeslUnknown_00431180;

// Abstract interface, vftable 0x00AE1BD4.
class FeslUnknown_0041E290
{
  public:
    virtual ~FeslUnknown_0041E290();                              // 0x0041E290 (scalar deleting)
    virtual void vf04(FeslUnknown_0041F960 *request, int id) = 0; // called by 0x004250D0, 0x004305B0
    virtual int vf08(FeslUnknown_0041F960 *packet) = 0;           // the packet's transaction id (0x00430D70)
    virtual int vf0C(const FeslUnknown_0041F960 *packet) = 0;     // the packet's status (0x00430D70)
    virtual bool vf10(int first, int second, int third);          // 0x004137D0 (folded)
    virtual FeslUnknown_00431180 *vf14(::ServiceHubImpl *hub, FeslUnknown_0041F960 *fields) = 0; // service for a TXN
    virtual unsigned vf18(const FeslUnknown_0041F960 *packet, char isRequest, char isFragmented) = 0;
    virtual bool vf1C(
        const FeslUnknown_0041F960 *packet) = 0;           // 0x00430D70: true routes an inbound reply as unsolicited
    virtual bool vf20(const FeslUnknown_0041F960 *packet); // 0x0091FC50 (folded); 0x00430D70: true = unsolicited push
    virtual int vf24(int value);                           // 0x009BD510 (folded)
    virtual bool vf28(int value);                          // 0x0091FC50 (folded)
};

} // namespace Fesl
