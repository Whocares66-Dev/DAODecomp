#pragma once

#include "Fesl/FeslUnknown_0041D1B0.h"

namespace Fesl
{

// The value interface embedded at TitleParametersImpl +0x1C4 has three slots
// at 0x00AE19D0. The same subobject occupies +0x14..+0x1F
// in the Aries receive packet at 0x00426B80.
class EndpointAddress : public Serializable
{
  public:
    virtual __forceinline ~EndpointAddress()
    {
    }
    __forceinline EndpointAddress() : address(0), port(0)
    {
    }
    EndpointAddress(const EndpointAddress &other) : address(other.address), port(other.port)
    {
    }
    __forceinline EndpointAddress &operator=(const EndpointAddress &other)
    {
        address = other.address;
        port = other.port;
        return *this;
    }
    virtual int vf04(void *output); // 0x0041CD10
    virtual int vf08(void *input);  // 0x0041CD40

    unsigned address;
    unsigned short port;
};

typedef char FeslUnknown_0041CD10_size[sizeof(EndpointAddress) == 0xC ? 1 : -1];

} // namespace Fesl
