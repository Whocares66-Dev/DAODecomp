// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <string.h>
#include "DirtySDK/NetConn.h"
#include "Fesl/ConnectionListener.h"
#include "Fesl/FeslUnknown_0041CC70.h"
#include "Fesl/FeslUnknown_0041E4B0.h"
#include "Fesl/FeslUnknown_0041F450.h"
#include "Fesl/FeslUnknown_00431710.h"
#include "Fesl/FeslUnknown_00431810.h"
#include "Fesl/FeslUnknown_00431AA0.h"
#include "Fesl/FeslUnknown_00431E40.h"
#include "Fesl/FeslUnknown_00431E50.h"
#include "Fesl/FeslUnknown_00431ED0.h"
#include "Fesl/FeslUnknown_00431F10.h"
#include "Fesl/FeslUnknown_00432B50.h"
#include "Fesl/FeslUnknown_00433580.h"
#include "Fesl/FeslUnknown_00433760.h"
#include "Fesl/FeslUnknown_00435070.h"
#include "Fesl/TitleParameters.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"

extern Fesl::FeslUnknown_00431810 *DAT_00C1DA20;
extern Fesl::TitleParameters *DAT_00C1DA08;

namespace Fesl
{
// The header declares these ConnectionListener slots without the int their dispatchers pass.
typedef void (ConnectionListener::*ListenerStatus)(int);
typedef void (ConnectionListener::*ListenerStatus3)(int, int, int);
typedef void (ConnectionListener::*ListenerPair)(void *, int);

// The header declares the DirtySDK entry point without the (unused) parameter its callers push.
typedef unsigned(__cdecl *NetConnStartupCall)(const char *);

// The session settings' status, read once.
static __forceinline unsigned LoadStatus(const int *status)
{
    return *(volatile unsigned *)status;
}

static __forceinline FeslUnknown_00433210 *ActiveListeners(FeslUnknown_00431AA0 *owner)
{
    return owner->overrideListeners ? owner->overrideListeners : &owner->listeners;
}
} // namespace Fesl

using namespace Fesl;

// Handler 14's destructor chain is inline here.
__forceinline FeslUnknown_004311C0::~FeslUnknown_004311C0()
{
}

// Handler 14: once the theater connection exists, listens for its state and starts the lookup; otherwise waits.
// From src/ThirdParty_Fesl/0x00431E50_FUN_00431E50.cpp
// FUNCTION: 0x00431E50
void FeslUnknown_00431E50::OnActivate(int arg)
{
    FeslUnknown_00431AA0 *owner = static_cast<FeslUnknown_00431AA0 *>(dispatcher);
    ServiceHubImpl *hub = DAT_00C1D9E4;
    owner->unk74 = 4;
    if (hub->managers[3])
    {
        TransactorImpl *transactor = hub->unkF4;
        transactor->unk33C0->FUN_00423550(this, reinterpret_cast<int>(transactor));
        hub->FUN_00430210();
        pending = false;
    }
    else
        pending = true;
}

// Starts DirtySDK networking unless the dispatcher keeps it up (flag bit 0) or NetConn is already open.
// From src/ThirdParty_Fesl/0x00431F10_FUN_00431F10.cpp
// FUNCTION: 0x00431F10
int FeslUnknown_00431F10::vf36()
{
    if ((dispatcher->flags12C & 1) == 0)
    {
        if (DirtySDK::NetConnStatus(0x6f70656e, 0, 0, 0) == 0)
        {
            return reinterpret_cast<NetConnStartupCall>(DirtySDK::NetConnStartup)(0);
        }
    }
    return 0;
}

// The handlers' default slots 20 and 21: the dispatcher re-enters its post-login state.
// FUNCTION: 0x004322B0
void FeslUnknown_0041D430::vf50()
{
    static_cast<FeslUnknown_00431AA0 *>(dispatcher)->FUN_00431AB0();
}

// Folded with vf50 at 0x004322B0.
void FeslUnknown_0041D430::vf54()
{
    static_cast<FeslUnknown_00431AA0 *>(dispatcher)->FUN_00431AB0();
}

// From src/ThirdParty_Fesl/0x00432590_FUN_00432590.cpp
// FUNCTION: 0x00432590
void FeslUnknown_00431810::vf20(int a, int b, int c)
{
    FeslUnknown_00431AA0 *owner = dispatcher;
    if (owner)
        owner->activeHandler->vf38(a, b, 0, c);
}

// Reports the error and tells the listeners which step failed.
// From src/ThirdParty_Fesl/0x00432700_FUN_00432700.cpp
// FUNCTION: 0x00432700
void FeslUnknown_00431AA0::FUN_00432700(int op, int error)
{
    if (error == 0xa0 || error == 0xa3)
        FUN_0041E7E0(0x41434354, 0x45525252, error);
    if (op == 2)
    {
        FeslUnknown_00433210 *p = overrideListeners;
        if (!p)
            p = &listeners;
        p->FUN_00438090(&ConnectionListener::OnDisconnected, error);
        return;
    }
    if (op == 3)
    {
        FeslUnknown_00433210 *p = overrideListeners;
        if (!p)
            p = &listeners;
        p->FUN_00438090(reinterpret_cast<ListenerStatus>(&ConnectionListener::vf18), error);
        return;
    }
    if (op == 4)
    {
        FeslUnknown_00433210 *p = overrideListeners;
        if (!p)
            p = &listeners;
        p->FUN_00438090(&ConnectionListener::OnConnectionLost, error);
        return;
    }
    if (op == 5)
    {
        FeslUnknown_00433210 *p = overrideListeners;
        if (!p)
            p = &listeners;
        p->FUN_00438090(&ConnectionListener::OnTermsOfServiceError, error);
        return;
    }
    if (op == 6)
    {
        (overrideListeners ? overrideListeners : &listeners)
            ->FUN_004380E0(static_cast<ListenerStatus3>(&ConnectionListener::OnLoginFailed), error, 0, 0);
        return;
    }
    if (op == 7)
    {
        (overrideListeners ? overrideListeners : &listeners)
            ->FUN_004380E0(static_cast<ListenerStatus3>(&ConnectionListener::OnAuthFailed), error, 0, 0);
        return;
    }
    if (op == 8)
    {
        FeslUnknown_00433210 *p = overrideListeners;
        if (!p)
            p = &listeners;
        p->FUN_00438090(&ConnectionListener::OnPersonaListFailed, error);
        return;
    }
    if (op == 9)
    {
        FeslUnknown_00433210 *p = overrideListeners;
        if (!p)
            p = &listeners;
        p->FUN_00438090(&ConnectionListener::OnLoginError, error);
        return;
    }
    if (op == 10)
    {
        FeslUnknown_00433210 *p = overrideListeners;
        if (!p)
            p = &listeners;
        p->FUN_00438090(reinterpret_cast<ListenerStatus>(&ConnectionListener::vf34), error);
    }
}

// Tells the listeners about the session's account: slot 19 when the text is to be cleared, else slot 18.
// From src/ThirdParty_Fesl/0x00432C10_FUN_00432C10.cpp
// FUNCTION: 0x00432C10
void FeslUnknown_00432B50::vf4C()
{
    FeslUnknown_00431AA0 *owner = static_cast<FeslUnknown_00431AA0 *>(dispatcher);
    int account = reinterpret_cast<int>(owner->session->account);
    if (clearText != 0)
    {
        ActiveListeners(owner)->FUN_00438090(reinterpret_cast<ListenerStatus>(&ConnectionListener::vf4C), account);
    }
    else
    {
        ActiveListeners(owner)->FUN_00438090(reinterpret_cast<ListenerStatus>(&ConnectionListener::OnAccountCreated),
                                             account);
    }
}

// Passes the session's first string list and the record to the listeners (slot 23).
// From src/ThirdParty_Fesl/0x00432C70_FUN_00432C70.cpp
// FUNCTION: 0x00432C70
void FeslUnknown_00431E40::vf4C()
{
    FeslUnknown_00431AA0 *owner = static_cast<FeslUnknown_00431AA0 *>(dispatcher);
    void *list = owner->session->list04;
    (owner->overrideListeners ? owner->overrideListeners : &owner->listeners)
        ->FUN_00437E20(reinterpret_cast<ListenerPair>(&ConnectionListener::OnPersonaNameSuggested), list,
                       reinterpret_cast<int>(record));
}

// From src/ThirdParty_Fesl/0x00432CA0_FUN_00432CA0.cpp
// FUNCTION: 0x00432CA0 Fesl::FeslUnknown_00431E50::`scalar deleting destructor'
FeslUnknown_00431E50 *EmitHandler14()
{
    return new FeslUnknown_00431E50;
}

// Searches the listener list and clears the matching entry.
// From src/ThirdParty_Fesl/0x004332E0_FUN_004332E0.cpp
// FUNCTION: 0x004332E0
void FeslUnknown_00431810::RemoveConnectionListener(ConnectionListener *listener)
{
    if (listener)
    {
        void **p = listeners.entries.first;
        if (p != listeners.entries.last)
        {
            do
            {
                if (*p == listener)
                {
                    *p = 0;
                    return;
                }
                ++p;
            } while (p != listeners.entries.last);
        }
    }
}

// From src/ThirdParty_Fesl/0x00433580_FUN_00433580.cpp
// FUNCTION: 0x00433580
void FeslUnknown_00433580::OnActivate(int arg)
{
    DAT_00C1DA20->GetStateListeners()->FUN_00433210(&FeslUnknown_0041CC70::vf10);
}

// From src/ThirdParty_Fesl/0x004335A0_FUN_004335A0.cpp
// FUNCTION: 0x004335A0
void FeslUnknown_00431ED0::vf0C()
{
    if (pending != 0)
    {
        FeslUnknown_00431AA0 *owner = static_cast<FeslUnknown_00431AA0 *>(dispatcher);
        FeslUnknown_00433210 *target = owner->overrideListeners;
        if (target == 0)
        {
            target = &owner->listeners;
        }
        target->FUN_00433210(&ConnectionListener::OnAuthNotReady);
        pending = 0;
    }
}

// Copies a record's text, flag and strings into a type-7 record.
// From src/ThirdParty_Fesl/0x00433760_FUN_00433760.cpp
// FUNCTION: 0x00433760
FeslUnknown_00433760::FeslUnknown_00433760(const FeslUnknown_00431710 *source) : type(7), record(source)
{
}

// Ends the session when one is active, then tells the state listeners (slot 7) and resets the title's subobject.
// From src/ThirdParty_Fesl/0x00433EC0_FUN_00433EC0.cpp
// FUNCTION: 0x00433EC0
void FeslUnknown_00431AA0::FUN_00433EC0()
{
    if (activeHandler && (unk74 || unk78))
    {
        FUN_00433B10(0, 0, 5, "");
        FeslUnknown_0041D430 *handler = activeHandler;
        if (handler)
            handler->vf0C();
    }
    DAT_00C1DA20->GetStateListeners()->FUN_00433210(&FeslUnknown_0041CC70::vf1C);
    static_cast<FeslUnknown_0041F450 *>(DAT_00C1DA08->GetSubobject1D8())->FUN_0041F5E0();
}

// Sends a state message through the dispatcher unless it is busy.
// From src/ThirdParty_Fesl/0x00433F20_FUN_00433F20.cpp
// FUNCTION: 0x00433F20
bool FeslUnknown_0041D430::FUN_00433F20(int status)
{
    FeslUnknown_00431AA0 *owner = static_cast<FeslUnknown_00431AA0 *>(dispatcher);
    unsigned st = LoadStatus(&owner->session->settings.mode);
    if ((st == 0 || st == 1) && owner->unk12A == 0)
    {
        if (st == 1)
        {
            struct
            {
                unsigned type;
                int value;
            } m;
            m.type = st;
            m.value = status;
            owner->FUN_0042C430(0x10, reinterpret_cast<int>(&m));
            return true;
        }
        owner->FUN_00433B10(-220, 2, 5, "");
        return true;
    }
    return false;
}
