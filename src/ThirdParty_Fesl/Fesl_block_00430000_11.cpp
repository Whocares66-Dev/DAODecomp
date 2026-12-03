// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/DebugImpl.h"
#include "Fesl/ConnectionStateHandler.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/CountryActivation.h"
#include "ServiceHubImpl.h"

// From src/ThirdParty_Fesl/0x00431D70_FUN_00431D70.cpp
// FUNCTION: 0x00431D70
Fesl::CountryActivation &Fesl::CountryActivation::operator=(const CountryActivation &other)
{
    type = other.type;
    data = other.data;
    mode = other.mode;
    countryCode[0] = other.countryCode[0];
    countryCode[1] = other.countryCode[1];
    countryCode[2] = other.countryCode[2];
    countryCode[3] = other.countryCode[3];
    optInFlag = other.optInFlag;
    countryFlags = other.countryFlags;
    return *this;
}
