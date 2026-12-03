// FLAGS: /O2 /Ob2 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AllocatorImpl.h"
#include "Fesl/ConnectionListener.h"
#include "Fesl/ConnectionSession.h"
#include "Fesl/ConnectionState13.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/ListenerList.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/NameListReader.h"
#include "Fesl/TextList.h"
#include "Fesl/TxnPacket.h"
#include <EASTL/string.h>
#include <new>

using namespace Fesl;

template <> __forceinline eastl::vector<eastl::string *>::vector() : base_type()
{
}
template <> void TextStore::Strings::reserve(TextStore::Strings::size_type);
extern template void ListenerList::Notify3<ConnectionListener, int, int, int>(void (ConnectionListener::*)(int, int,
                                                                                                           int),
                                                                              int, int, int);

int FUN_0041E7E0(int, int, int);
void __fastcall FUN_004361C0(TextStore *, int, const eastl::string *);

// From src/ThirdParty_Fesl/0x004365F0_FUN_004365F0.cpp
// Processes a response and dispatches the resulting list or error.
// FUNCTION: 0x004365F0
void ConnectionState13::FUN_004365F0(TxnPacket *input, int unused)
{
    pendingRequestId = 0;
    if (!input->GetStatus())
    {
        NameListReader context;
        context.Init(input);
        TextList *owner = static_cast<ConnectionStateMachine *>(dispatcher)->session->list04;
        owner->Clear();
        if (!owner->strings)
        {
            TextStore::Strings *p = static_cast<TextStore::Strings *>(
                Allocator::GetInstance()->vf07_Allocate(sizeof(TextStore::Strings), 0));
            owner->strings = p;
            if (p)
                new (p) TextStore::Strings();
        }
        owner->strings->reserve(4);
        int bufferStorage[64];
        char *buffer = (char *)bufferStorage;
        while (context.ReadNext(buffer, 256))
        {
            eastl::string value(buffer);
            ((void(__thiscall *)(TextStore *, const eastl::string *))FUN_004361C0)(owner, &value);
        }
        static_cast<ConnectionStateMachine *>(dispatcher)
            ->GetListeners()
            ->Notify2((ListenerList::Callback2)ListenerSlot(&ConnectionListener::OnPersonaNameSuggested), (int)owner,
                      (int)record);
    }
    else
    {
        ConnectionStateMachine *machine = static_cast<ConnectionStateMachine *>(dispatcher);
        unsigned result = input->GetStatus();
        if (result == 0xa0 || result == 0xa3)
            FUN_0041E7E0(0x41434354, 0x45525252, result);
        machine->GetListeners()->Notify3(&ConnectionListener::OnLoginFailed, (int)result, 0, 0);
    }
}
