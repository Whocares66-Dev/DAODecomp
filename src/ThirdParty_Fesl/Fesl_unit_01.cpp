// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AriesConnection.h"
#include "Fesl/ConnectionStateNotifier.h"
#include "Fesl/Transactor.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"

// Starts an operation or reports an error when its argument is null.
// From src/ThirdParty_Fesl/0x0041E3B0_FUN_0041E3B0.cpp
// FUNCTION: 0x0041E3B0
void ServiceHubImpl::FUN_0041E3B0(int value, void *arg)
{
    if (arg)
    {
        theaterTransactor->stateNotifier->NotifyStateChange(2, 0);
        theaterFields.port = static_cast<short>(value);
        theaterFields.address = reinterpret_cast<int>(arg);
        theaterConnection->Connect(&theaterFields, false);
    }
    else
    {
        int error = -0xcb;
        theaterTransactor->stateNotifier->NotifyStateChange(0, &error);
    }
}

// Processes expired entries and records the earliest remaining deadline.
// From src/ThirdParty_Fesl/0x0042A010_FUN_0042A010.cpp
// FUNCTION: 0x0042A010
void TransactorImpl::FUN_0042A010(unsigned now)
{
    bool clean = true;
    unsigned earliest = 0;
    unsigned count = transactions.mpEnd - transactions.mpBegin;
    if (count)
    {
        for (unsigned i = 0; i != count; ++i)
        {
            Fesl::PendingTransaction *entry = &transactions.mpBegin[i];
            if (entry->state)
            {
                unsigned entryDeadline = entry->timeout;
                if (now >= entryDeadline)
                {
                    FUN_00429F00(entry, -102);
                    clean = false;
                }
                else
                {
                    if (!earliest || earliest > entryDeadline)
                        earliest = entryDeadline;
                }
            }
        }
        if (!clean)
            return;
    }
    deadline = earliest;
}
