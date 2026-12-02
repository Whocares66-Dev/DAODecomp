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
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual bool vf10(int first, int second, int third);                                         // 0x004137D0 (folded)
    virtual FeslUnknown_00431180 *vf14(::ServiceHubImpl *hub, FeslUnknown_0041F960 *fields) = 0; // service for a TXN
    virtual unsigned vf18(const FeslUnknown_0041F960 *packet, char isRequest, char isFragmented) = 0;
    virtual void vf1C() = 0;
    virtual bool vf20(int value); // 0x0091FC50 (folded)
    virtual int vf24(int value);  // 0x009BD510 (folded)
    virtual bool vf28(int value); // 0x0091FC50 (folded)
};

} // namespace Fesl
