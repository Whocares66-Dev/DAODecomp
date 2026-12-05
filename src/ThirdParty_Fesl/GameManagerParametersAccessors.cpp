// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/GameManagerParametersImpl.h"

// FUNCTION: 0x00423FD0
bool Fesl::GameManagerParametersImpl::IsUnsafeGamePacketDeliveryEnabled() const
{
    return (flags & 1) != 0;
}

// FUNCTION: 0x00423FE0
bool Fesl::GameManagerParametersImpl::IsTunnelingDisabled() const
{
    return ((flags >> 1) & 1) != 0;
}

// FUNCTION: 0x00423FF0
bool Fesl::GameManagerParametersImpl::IsUnsecureChannelEnabled() const
{
    return ((flags >> 2) & 1) != 0;
}

// FUNCTION: 0x00424000
void Fesl::GameManagerParametersImpl::SetGameListenPort(unsigned short value)
{
    gameListenPort = value;
}

// FUNCTION: 0x00424020
void Fesl::GameManagerParametersImpl::SetLanBroadcastPort(unsigned short value)
{
    lanBroadcastPort = value;
}

// FUNCTION: 0x00424040
int Fesl::GameManagerParametersImpl::GetDemanglerType() const
{
    return demanglerType;
}

// FUNCTION: 0x00424050
void Fesl::GameManagerParametersImpl::SetUnk4C(int value)
{
    param4C = value;
}

// FUNCTION: 0x00424070
void Fesl::GameManagerParametersImpl::SetUnk50(float value)
{
    param50 = value;
}

// FUNCTION: 0x00424080
float Fesl::GameManagerParametersImpl::GetUnk50() const
{
    return param50;
}
