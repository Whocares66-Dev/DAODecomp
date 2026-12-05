// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/Debug.h"
#include "TransactorImpl.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/CriticalSection.h"
#include "Fesl/PendingTransaction.h"
#include "Fesl/ConnectionStateNotifier.h"
#include <intrin.h>

extern Fesl::GlobalCriticalSection DAT_00BF1DD4;

// From src/ThirdParty_Fesl/0x00420820_FUN_00420820.cpp
// FUNCTION: 0x00420820
void TransactorImpl::OnConnected()
{
    DAT_00C1D9E8->Write("conn made\n");
    stateNotifier->NotifyStateChange(3, 0);
}

// From src/ThirdParty_Fesl/0x00420850_FUN_00420850.cpp
// FUNCTION: 0x00420850
void TransactorImpl::OnClosed()
{
    Fesl::Debug *logger = DAT_00C1D9E8;
    logger->Write("conn broken\n");
    stateNotifier->NotifyStateChange(0, 0);
}

// From src/ThirdParty_Fesl/0x00420880_FUN_00420880.cpp
// Logs a connection error and forwards it to the connection state listeners.
// FUNCTION: 0x00420880
void TransactorImpl::OnError(int error)
{
    Fesl::Debug *logger = DAT_00C1D9E8;
    int local = error;
    logger->Printf(0, "conn err %d\n", error);
    stateNotifier->NotifyStateChange(0, &local);
}

// FUNCTION: 0x00420960
TransactorImpl::Slot *TransactorImpl::FUN_00420960()
{
    for (int i = 0; i < 0x20; ++i)
    {
        if (!slots[i].used)
        {
            slots[i].used = true;
            if (i + 1 > slotCount)
                slotCount = i + 1;
            return &slots[i];
        }
    }
    return 0;
}

// FUNCTION: 0x004209A0
TransactorImpl::Slot *TransactorImpl::FUN_004209A0(Fesl::HandlerKey *value)
{
    int i = 0;
    if (value)
    {
        int limit = slotCount;
        Slot *record = slots;
        for (;;)
        {
            _ReadWriteBarrier();
            if (!value || i >= limit)
                break;
            if (record->used && value->Matches(record->key))
                return record;
            ++i;
            ++record;
        }
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x004209F0_FUN_004209F0.cpp
// Sets the transaction's deadline and keeps the earliest one.
// FUNCTION: 0x004209F0
void TransactorImpl::FUN_004209F0(Fesl::PendingTransaction *transaction, unsigned delay)
{
    Fesl::CriticalSection &clock = DAT_00BF1DD4;
    unsigned now = clock.GetTickCount();
    transaction->timeout = now + delay;
    if (!deadline || transaction->timeout < deadline)
        deadline = transaction->timeout;
}
