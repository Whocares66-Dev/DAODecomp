// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/ConnectionListener.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/ConnectionSession.h"
#include "Fesl/ConnectionState9.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/CountryListReader.h"
#include "Fesl/CountryRecord.h"
#include "Fesl/CountryTable.h"
#include "Fesl/FeslUnknown_0041E270.h"
#include "Fesl/FeslUnknown_00434E40.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/ListenerList.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/UserManagerImpl.h"
#include "ServiceHubImpl.h"

struct Item;
void __fastcall FUN_004359F0(Fesl::PtrVector **, void *, Item *);
int FUN_0041E7E0(int, int, int);

extern template void Fesl::ListenerList::Notify1<Fesl::ConnectionListener>(void (Fesl::ConnectionListener::*)(int),
                                                                           int);
extern template void Fesl::ListenerList::Notify1<Fesl::ConnectionListener, void>(
    void (Fesl::ConnectionListener::*)(void *), void *);

// From src/ThirdParty_Fesl/0x00435EC0_FUN_00435EC0.cpp
// Collects country records and dispatches the result or error.
// FUNCTION: 0x00435EC0
void Fesl::ConnectionState9::FUN_00435EC0(TxnPacket *field, int unused)
{
    if (!field->GetStatus())
    {
        CountryListReader list;
        CountryRecord item;
        list.Init(field);
        int count = 0;
        while (list.ReadNext(&item))
            ++count;
        CountryTable *record = static_cast<ConnectionStateMachine *>(dispatcher)->session->countries;
        record->Reserve(count);
        reinterpret_cast<int *>(&list)[1] = 0;
        while (list.ReadNext(&item))
            ((void(__thiscall *)(PtrVector **, Item *))FUN_004359F0)(reinterpret_cast<PtrVector **>(&record->entries),
                                                                     reinterpret_cast<Item *>(&item));
        static_cast<ConnectionStateMachine *>(dispatcher)
            ->GetListeners()
            ->Notify1(&ConnectionListener::OnCountryListReceived, static_cast<void *>(record));
    }
    else
    {
        ConnectionStateMachine *t = static_cast<ConnectionStateMachine *>(dispatcher);
        unsigned error = field->GetStatus();
        if (error == 0xa0 || error == 0xa3)
            FUN_0041E7E0(0x41434354, 0x45525252, error);
        t->GetListeners()->Notify1(&ConnectionListener::OnTermsOfServiceError, static_cast<int>(error));
    }
}

static __forceinline bool MatchesCurrentOwner(Fesl::FeslUnknown_004371B0 *self)
{
    Fesl::UserManagerImpl *users = static_cast<Fesl::UserManagerImpl *>(DAT_00C1D9E4->GetManager5());
    Fesl::UserInfo *obj = static_cast<Fesl::UserInfo *>(users->GetCurrentUser());
    __int64 value = self->owner.id;
    return value == obj->GetUnk88();
}

// From src/ThirdParty_Fesl/0x004371B0_FUN_004371B0.cpp
// Checks the current service state and compares its identifier with the stored
// identifier.
// FUNCTION: 0x004371B0
bool Fesl::FeslUnknown_004371B0::FUN_004371B0()
{
    return FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4) &&
           MatchesCurrentOwner(this);
}
