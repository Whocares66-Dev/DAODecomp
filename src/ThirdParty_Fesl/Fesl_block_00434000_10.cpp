// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"
#include "Fesl/ConnectionState10.h"
#include "Fesl/DefaultConnectionManager.h"
#include "Fesl/LoginCredentials.h"
#include "Fesl/TxnPacket.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// From src/ThirdParty_Fesl/0x00435FE0_FUN_00435FE0.cpp
// Filters an optional object pointer, copies it into the embedded CountryActivation,
// then updates the trailing data.
// FUNCTION: 0x00435FE0
void Fesl::ConnectionState10::OnActivate(const void *param)
{
    const CountryActivation *src = static_cast<const CountryActivation *>(param);
    CountryActivation *value;
    if (src != 0)
    {
        unsigned p = (unsigned)src;
        value = (CountryActivation *)(p & ((src->type != 4) - 1));
    }
    else
    {
        value = (CountryActivation *)0;
    }
    record = *value;
    FUN_00435560(record.countryCode);
}
