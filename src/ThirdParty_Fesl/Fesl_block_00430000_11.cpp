// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/DebugImpl.h"
#include "Fesl/FeslUnknown_0041D430.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/FeslUnknown_00431D70.h"
#include "ServiceHubImpl.h"

// From src/ThirdParty_Fesl/0x00431D70_FUN_00431D70.cpp
// FUNCTION: 0x00431D70
Fesl::FeslUnknown_00431D70 &Fesl::FeslUnknown_00431D70::operator=(const FeslUnknown_00431D70 &other)
{
    type = other.type;
    data = other.data;
    mode = other.mode;
    countryCode[0] = other.countryCode[0];
    countryCode[1] = other.countryCode[1];
    countryCode[2] = other.countryCode[2];
    countryCode[3] = other.countryCode[3];
    unk4B4 = other.unk4B4;
    unk4B8 = other.unk4B8;
    return *this;
}

// From src/ThirdParty_Fesl/0x004325E0_FUN_004325E0.cpp
// Forwards the argument to virtual slot 16 of the inner object's target, if
// present.
// FUNCTION: 0x004325E0
void Fesl::ConnectionManagerImpl::vf22(const char *value)
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf40(value);
}

// From src/ThirdParty_Fesl/0x00433C50_FUN_00433C50.cpp
// Handles connection state notifications and reports connection errors.
// FUNCTION: 0x00433C50
void Fesl::ConnectionStateMachine::OnStateChange(int state, TransactorImpl *connection, int *error)
{
    if (state != 0)
    {
        if (state == 4 && connection == hub->unkE0)
        {
            unk129 = true;
            activeHandler->vf20();
        }
        return;
    }
    if (unk128)
        return;
    if (error)
    {
        int e = *error;
        if (e == -205)
            return;
        int severity = 4;
        if (e == -201 || e == -203 || e == -202)
            severity = 2;
        if (connection == hub->unkE0)
            Fesl::Debug::GetInstance()->Write("FeslConn broken\n");
        else if (connection == hub->unkF4)
            Fesl::Debug::GetInstance()->Write("TheaterConn broken\n");
        FUN_00433B10(e, severity, 5, "");
    }
    else
    {
        FUN_00433B10(-205, 4, 5, "");
    }
}
