#pragma once
#include "Fesl/FeslUnknown_0041E290.h"

namespace Fesl
{

// The theater transaction transport: the stateless global 0x00BF1DE0 (vftable 0x00AE2770) that 0x00430100 installs
// as the theater transactor's transactionTransport. 0x00BF1DE4 (vftable 0x00AE279C) is its sibling.
class FeslUnknown_00420A30 : public FeslUnknown_0041E290
{
  public:
    virtual void vf04(FeslUnknown_0041F960 *request, int id);                                     // 0x004254C0
    virtual void vf08();                                                                          // 0x00420A30
    virtual void vf0C();                                                                          // 0x00420A60
    virtual FeslUnknown_00431180 *vf14(::ServiceHubImpl *hub, FeslUnknown_0041F960 *fields);      // 0x00420A70
    virtual unsigned vf18(const FeslUnknown_0041F960 *packet, char isRequest, char isFragmented); // 0x00420A80
    virtual void vf1C();                                                                          // 0x0091FC50 (folded)
};

} // namespace Fesl
