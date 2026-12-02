// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
// This unit uses the emitted key methods in 0x00431A30.
#pragma inline_depth(0)
#include "Fesl/FeslUnknown_004424B0.h"
#pragma inline_depth()
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include "Fesl/Allocator.h"
#include "Fesl/FeslUnknown_004231A0.h"
#include "Fesl/FeslUnknown_004235B0.h"
#include "Fesl/FeslUnknown_00420A30.h"
#include "Fesl/FeslUnknown_00426A80.h"
#include "Fesl/FeslUnknown_00427EC0.h"
#include "Fesl/FeslUnknown_00428B40.h"
#include "Fesl/FeslUnknown_00431350.h"
#include "Fesl/FeslUnknown_00431810.h"
#include "Fesl/FeslUnknown_00431AA0.h"
#include "Fesl/FeslUnknown_00431B50.h"
#include "Fesl/FeslUnknown_00431EF0.h"
#include "Fesl/FeslUnknown_00432220.h"
#include "Fesl/FeslUnknown_00432B50.h"
#include "Fesl/FeslUnknown_004337B0.h"
#include "Fesl/FeslUnknown_00435070.h"
#include "Fesl/FeslUnknown_00442710.h"
#include "Fesl/ServerInfo.h"
#include "Fesl/TitleParameters.h"
#include <EASTL/string.h>
#include <intrin.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

using namespace Fesl;

extern Fesl::Allocator *DAT_00C1D9E0;
extern Fesl::TitleParameters *DAT_00C1DA08;
extern Fesl::FeslUnknown_00431810 *DAT_00C1DA20;
extern Fesl::FeslUnknown_00420A30 DAT_00BF1DE0;

Fesl::FeslUnknown_00426A80 *FUN_00426D60(int size);            // 0x00426D60
Fesl::FeslUnknown_00428B40 *FUN_004297C0(ServiceHubImpl *hub); // 0x004297C0

__forceinline Fesl::FeslUnknown_004311C0::~FeslUnknown_004311C0()
{
}

// From src/ThirdParty_Fesl/0x00430100_FUN_00430100.cpp
// FUNCTION: 0x00430100
void ServiceHubImpl::FUN_00430100()
{
    if (services[18])
        goto done;
    unkF0 = FUN_00426D60(0x1fa0);
    unkF0->FUN_00426AB0(0);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *p;
    if (DAT_00C1D9E0)
        p = DAT_00C1D9E0->vf07_Allocate(0x36d0, 0);
    else
        p = malloc(0x36d0);
    unkF4 = p ? new (p) TransactorImpl(this) : 0;
    unkF0->SetListener(unkF4);
    unkF4->transport = unkF0;
    unkF4->transactionTransport = &DAT_00BF1DE0;
    FeslUnknown_0041D440 *q = unkF4;
    for (int i = 0; i < 16; ++i)
    {
        if (!listeners[i])
        {
            listeners[i] = q;
            void *result = FUN_004297C0(this);
            _ReadWriteBarrier();
            services[18] = result;
        done:
            _ReadWriteBarrier();
            return;
        }
    }
    services[18] = FUN_004297C0(this);
}

// From src/ThirdParty_Fesl/0x00430210_FUN_00430210.cpp
#pragma pointers_to_members(full_generality, multiple_inheritance)
typedef void (ServiceHubImpl::*LookupCallback)(int, void *);

// The lookup callback descriptor: FUN_00431FA0 calls the member function copied into the payload.
static __forceinline void MakeLookupCallbacks(FeslUnknown_004231A0::Callbacks &callbacks, ServiceHubImpl *receiver,
                                              const void *member, unsigned size)
{
    callbacks.payload.context = receiver;
    callbacks.callback = reinterpret_cast<FeslUnknown_004231A0::Callback>(&FUN_00431FA0);
    memcpy(callbacks.payload.bytes, member, size);
}

// Starts the theater lookup at the configured host and port, or through the
// lookup manager's fallback with the session locale.
// FUNCTION: 0x00430210
void ServiceHubImpl::FUN_00430210()
{
    FUN_00430100();
    unkF4->unk33C0->FUN_00423500(1, 0);

    const ServerInfo *source = static_cast<const ServerInfo *>(DAT_00C1DA08->GetServerInfo());
    const char *host = source->GetTheaterHostOverride();
    int port = source->GetTheaterPortOverride();
    if (*host)
    {
        if (port <= 0)
            port = 14300;
        LookupCallback method = &ServiceHubImpl::FUN_0041E3B0;
        FeslUnknown_004231A0::Callbacks callbacks;
        MakeLookupCallbacks(callbacks, this, &method, sizeof(method));
        unk04->Lookup(host, port, callbacks);
    }
    else
    {
        FeslUnknown_00432220 *settings = DAT_00C1DA20->FUN_00431850();
        LookupCallback method = &ServiceHubImpl::FUN_0041E3B0;
        FeslUnknown_004231A0::Callbacks callbacks;
        MakeLookupCallbacks(callbacks, this, &method, sizeof(method));
        FeslUnknown_00427EC0 *lookup = unk04;
        lookup->vf10((int)source->GetClientString(), (int)settings->locale, port, callbacks);
    }
}

// From src/ThirdParty_Fesl/0x00431840_FUN_00431840.cpp
// FUNCTION: 0x00431840
char *FeslUnknown_00431810::vf26()
{
    if (dispatcher != 0)
    {
        return dispatcher->text84;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00431A10_FUN_00431A10.cpp
// FUNCTION: 0x00431A10
char *FeslUnknown_00431810::vf31()
{
    FeslUnknown_00431AA0 *owner = dispatcher;
    if (owner != 0)
    {
        FeslUnknown_00432220 *settings = &owner->session->settings;
        if (settings != 0)
            return settings->locale;
    }
    return 0;
}

#pragma inline_depth(0)
// Verify the out-of-line key methods used by this caller.
// FUNCTION: 0x00442230 Fesl::FeslUnknown_004424B0::`scalar deleting destructor'
// FUNCTION: 0x004424B0 Fesl::FeslUnknown_004424B0::FeslUnknown_004424B0
// FUNCTION: 0x004424E0 Fesl::FeslUnknown_004424B0::~FeslUnknown_004424B0

// FUNCTION: 0x00431A30
void FeslUnknown_00431AA0::FUN_00431A30(const char *text, const char *name, __int64 id)
{
    char *dst = text84;
    if (!text)
        *dst = 0;
    else
        strncpy(dst, text, 0x80);
    typedef FeslUnknown_004424B0 Key;
    union {
        __int64 alignment;
        unsigned words[sizeof(Key) / sizeof(unsigned)];
    } storage;
    Key *key = reinterpret_cast<Key *>(storage.words);
    // VC8 allows explicit construction in this aligned local storage.
    key->Key::FeslUnknown_004424B0(0, 0);
    ServiceHubImpl *hub = DAT_00C1D9E4;
    static_cast<FeslUnknown_00442710 *>(hub->GetManager5())->FUN_004437C0(key, id, name);
    key->Key::~Key();
    _ReadWriteBarrier();
}
#pragma inline_depth()

// From src/ThirdParty_Fesl/0x00431AB0_FUN_00431AB0.cpp
// FUNCTION: 0x00431AB0
void FeslUnknown_00431AA0::FUN_00431AB0()
{
    int list[10] = {7, 8, 9, 10, 11, 12, 13, 14, 15, -1};
    for (int i = 0; list[i] != -1; i++)
    {
        if (activeHandler->key == list[i])
        {
            if (session->settings.mode == 1)
            {
                FUN_0042C430(0x10, 0);
                return;
            }
            FUN_0042C430(0x12, 0);
            return;
        }
    }
}

// From src/ThirdParty_Fesl/0x00431B50_FUN_00431B50.cpp
// Linear search of the list for the entry whose code equals the given string.
// FUNCTION: 0x00431B50
FeslUnknown_00431160::Entry *FeslUnknown_00431B50::FindByCode(const char *code)
{
    for (unsigned int i = 0; i < GetCount(); i++)
    {
        Entry *item = GetAt(i);
        if (strcmp(item->code, code) == 0)
            return item;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00432490_FUN_00432490.cpp
// Forwards to slot 7 of the dispatcher's active handler.
// FUNCTION: 0x00432490
void FeslUnknown_00431810::vf08()
{
    FeslUnknown_00431AA0 *p = dispatcher;
    if (p != 0)
        p->activeHandler->vf1C();
}

// From src/ThirdParty_Fesl/0x00432B80_FUN_00432B80.cpp
// Clears the pending account text, enters the error state, or enters state 7.
// FUNCTION: 0x00432B80
void FeslUnknown_00432B50::vf50()
{
    if (clearText)
    {
        strncpy(static_cast<FeslUnknown_00431AA0 *>(dispatcher)->session->account->textA0, "", 128);
        clearText = 0;
        vf4C();
    }
    else if (reportError)
    {
        FeslUnknown_00431EF0::Activation r;
        r.unk0C = error;
        r.type = 0;
        r.unk04 = 0;
        r.unk08 = 0;
        r.unk10 = 1;
        dispatcher->FUN_0042C430(0x12, (int)&r);
    }
    else
    {
        dispatcher->FUN_0042C430(7, 0);
    }
}

// From src/ThirdParty_Fesl/0x00433270_FUN_00433270.cpp
// The string copy the FESL callers share. The exe's AllocateSelf(n + 1) is inline here.
// FUNCTION: 0x00433270 eastl::basic_string<char>::RangeInitialize
template <> void eastl::string::RangeInitialize(const char *pBegin, const char *pEnd)
{
    const size_type n = (size_type)(pEnd - pBegin);
    const size_type capacity = n + 1;
    if (capacity > 1)
    {
        mpBegin = DoAllocate(capacity);
        mpEnd = mpBegin;
        mpCapacity = mpBegin + capacity;
    }
    else
        AllocateSelf();
    mpEnd = CharStringUninitializedCopy(pBegin, pEnd, mpBegin);
    *mpEnd = 0;
}

__forceinline FeslUnknown_004337B0::~FeslUnknown_004337B0()
{
    if (record)
    {
        record->FUN_00431710(0, 0);
        Allocator::GetInstance()->vf08_Free(record, 0);
    }
}

// From src/ThirdParty_Fesl/0x004337B0_FUN_004337B0.cpp
// FUNCTION: 0x004337B0 Fesl::FeslUnknown_004337B0::`scalar deleting destructor'
void EmitHandler12Destructor(FeslUnknown_004337B0 *handler)
{
    handler->FeslUnknown_004337B0::~FeslUnknown_004337B0();
}
