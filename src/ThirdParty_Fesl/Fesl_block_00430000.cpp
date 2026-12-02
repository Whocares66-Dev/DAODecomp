// FLAGS: /O2 /Ob1 /Oy /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include "Fesl/Allocator.h"
#include "Fesl/ConnectionListener.h"
#include "Fesl/FeslUnknown_0041CB10.h"
#include "Fesl/FeslUnknown_0041CBB0.h"
#include "Fesl/FeslUnknown_0041E810.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_00425230.h"
#include "Fesl/FeslUnknown_004235B0.h"
#include "Fesl/FeslUnknown_00426A80.h"
#include "Fesl/FeslUnknown_00427EC0.h"
#include "Fesl/FeslUnknown_00431160.h"
#include "Fesl/FeslUnknown_004311F0.h"
#include "Fesl/FeslUnknown_00431E30.h"
#include "Fesl/FeslUnknown_00431280.h"
#include "Fesl/FeslUnknown_00431300.h"
#include "Fesl/FeslUnknown_00431710.h"
#include "Fesl/FeslUnknown_00431AA0.h"
#include "Fesl/FeslUnknown_00431B50.h"
#include "Fesl/FeslUnknown_00431E40.h"
#include "Fesl/FeslUnknown_00431F10.h"
#include "Fesl/FeslUnknown_004328C0.h"
#include "Fesl/FeslUnknown_004337B0.h"
#include "Fesl/FeslUnknown_00433E60.h"
#include "Fesl/FeslUnknown_00435070.h"
#include "Fesl/TitleParameters.h"
#include "DirtySDK/NetConn.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

using namespace Fesl;

extern Fesl::Allocator *DAT_00C1D9E0;
extern Fesl::TitleParameters *DAT_00C1DA08;
extern Fesl::FeslUnknown_0041E860 DAT_00BF1DD4;
extern Fesl::FeslUnknown_00425230 DAT_00BF1DDC;

Fesl::FeslUnknown_00427EC0 *FUN_00428400(ServiceHubImpl *hub); // 0x00428400
Fesl::FeslUnknown_00426A80 *FUN_00426D60(int size);            // 0x00426D60

namespace DirtySDK
{
// The exe pushes the shutdown flags (0x00431F40); NetConn.h declares the call without them.
int __cdecl NetConnShutdown(int flags);
} // namespace DirtySDK

__forceinline Fesl::FeslUnknown_004311C0::~FeslUnknown_004311C0()
{
}

// From src/ThirdParty_Fesl/0x00430000_FUN_00430000.cpp
// FUNCTION: 0x00430000
void ServiceHubImpl::FUN_00430000()
{
    if (unk04)
        return;
    unk04 = FUN_00428400(this);
    unkDC = FUN_00426D60(static_cast<const Fesl::FeslUnknown_0041CBB0 *>(DAT_00C1DA08->GetFrameworkParameters())
                             ->GetPacketFragmentationSize());
    unkDC->FUN_00426AB0(0);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *mem = DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(0x36d0, 0) : malloc(0x36d0);
    TransactorImpl *transactor = mem ? new (mem) TransactorImpl(this) : 0;
    unkE0 = transactor;
    unkDC->SetListener(transactor);
    unkE0->transport = unkDC;
    unkE0->transactionTransport = &DAT_00BF1DDC;
    AddListener(unkE0);
}

// From src/ThirdParty_Fesl/0x004303C0_FUN_004303C0.cpp
// FUNCTION: 0x004303C0
bool TransactorImpl::FUN_004303C0(FeslUnknown_0041F960 *packet, int id)
{
    FeslUnknown_00422640 *transaction;
    if (id)
        transaction = FUN_00425020(id);
    else if (activeTransaction)
        transaction = FUN_00425020(activeTransaction);
    else
    {
        transaction = FUN_0042FC80();
        if (transaction)
            activeTransaction = transaction->id;
    }
    if (transaction)
    {
        if (FUN_00424CE0(packet, transaction))
            FUN_00425060(transaction);
        return true;
    }
    return false;
}

// From src/ThirdParty_Fesl/0x00430720_FUN_00430720.cpp
// FUNCTION: 0x00430720
int TransactorImpl::FUN_00430720(FeslUnknown_0041F960 *request)
{
    if (request->GetStatusValue())
        return -103;
    int kind = request->GetUnk28();
    if (kind != unk33C0->GetValue())
        return -105;
    FeslUnknown_00422640 *transaction = FUN_0042FC80();
    FeslUnknown_0041E810 &clock = DAT_00BF1DD4;
    unsigned timeout = clock.GetTickCount() + 10000;
    transaction->unk50 = timeout;
    if (!deadline || timeout < deadline)
        deadline = timeout;
    transaction->state = 1;
    transactionTransport->vf04(request, transaction->id);
    request->SetUnk24(transaction->id);
    request->SetFlags(transactionTransport->vf18(request, 1, 0));
    volatile int result = 0;
    FeslUnknown_0041CB10 *log = FeslUnknown_0041CB10::GetInstance();
    transaction->debugError = log->vf24((int)request, (int)transactionTransport->vf14(DAT_00C1D9E4, request));
    if (!transaction->debugError)
        return FUN_0042FB90(request, "->O");
    ++submittedTransactionCount;
    return result;
}

// From src/ThirdParty_Fesl/0x00431160_FUN_00431160.cpp
// FUNCTION: 0x00431160 Fesl::FeslUnknown_00431160::`scalar deleting destructor'
void EmitCountryListInterfaceDestructor(FeslUnknown_00431160 *list)
{
    list->FeslUnknown_00431160::~FeslUnknown_00431160();
}

// From src/ThirdParty_Fesl/0x004311A0_FUN_004311A0.cpp
// FUNCTION: 0x004311A0 Fesl::FeslUnknown_004311A0::`scalar deleting destructor'
void EmitConnectionInterfaceDestructor(FeslUnknown_004311A0 *connection)
{
    connection->FeslUnknown_004311A0::~FeslUnknown_004311A0();
}

// From src/ThirdParty_Fesl/0x004311F0_FUN_004311F0.cpp
// FUNCTION: 0x004311F0
FeslUnknown_004311F0 &FeslUnknown_004311F0::operator=(const FeslUnknown_004311F0 &other)
{
    const char *src = other.text04;
    char *dst = text04;
    if (src == 0)
        *dst = 0;
    else
        strncpy(dst, src, 0x80);
    src = other.text84;
    dst = text84;
    if (src == 0)
        *dst = 0;
    else
        strncpy(dst, src, 0x20);
    src = other.textA4;
    dst = textA4;
    if (src == 0)
        *dst = 0;
    else
        strncpy(dst, src, 0x400);
    unk4A4 = other.unk4A4;
    return *this;
}

// From src/ThirdParty_Fesl/0x00431280_FUN_00431280.cpp
// FUNCTION: 0x00431280
FeslUnknown_00431280::FeslUnknown_00431280(FeslUnknown_0041F960 *packet)
{
    reply = packet;
    reply->FUN_0041FDE0("lkey", (unsigned char *)lkey, 128);
    userId = reply->FUN_00424630("userId", 0);
    if (!reply->FUN_0041FDE0("encryptedLoginInfo", (unsigned char *)encryptedLoginInfo, 1024))
        encryptedLoginInfo[0] = 0;
    reply->FUN_0041FDE0("nuid", (unsigned char *)nuid, 128);
}

// From src/ThirdParty_Fesl/0x00431300_FUN_00431300.cpp
// Copies the first 0x400 bytes and then the trailing 0x40-byte region.
// FUNCTION: 0x00431300
FeslUnknown_00431300 &FeslUnknown_00431300::operator=(const FeslUnknown_00431300 &other)
{
    if (other.text == 0)
    {
        text[0] = 0;
    }
    else
    {
        strncpy(text, other.text, 0x400);
    }

    const char *tail = other.shortText;
    char *destination = shortText;
    if (tail == 0)
    {
        *destination = 0;
        return *this;
    }

    strncpy(destination, tail, 0x40);
    return *this;
}

// From src/ThirdParty_Fesl/0x00431710_FUN_00431710.cpp
// Frees existing strings and copies up to four input strings.
// FUNCTION: 0x00431710
void FeslUnknown_00431710::FUN_00431710(const char **source, int count)
{
    FeslUnknown_00431710 *self = this;
    int i = 0;
    int zero = i;
    if (self->stringCount > i)
    {
        for (int j = i; j < self->stringCount; ++j)
            Allocator::GetInstance()->vf08_Free(self->strings[j], zero);
        Allocator::GetInstance()->vf08_Free(self->strings, 2);
        self->strings = (char **)zero;
        self->stringCount = zero;
    }
    if (count > i)
    {
        if (count > 4)
            count = 4;
        self->strings = (char **)Allocator::GetInstance()->vf07_Allocate(count * 4, zero);
        for (; i < count; ++i)
        {
            const char *s = source[i];
            char *p;
            if (!s)
                p = 0;
            else
            {
                unsigned len = (unsigned)strlen(s);
                p = (char *)Allocator::GetInstance()->vf07_Allocate(len + 1, 0);
                strcpy(p, s);
            }
            self->strings[i] = p;
        }
        self->stringCount = count;
    }
}

// From src/ThirdParty_Fesl/0x00431810_FUN_00431810.cpp
// FUNCTION: 0x00431810
unsigned FeslUnknown_00431810::vf05()
{
    FeslUnknown_00431AA0 *owner = dispatcher;
    if (owner == 0)
        return 0;
    return owner->unk130;
}

// From src/ThirdParty_Fesl/0x00431820_FUN_00431820.cpp
// FUNCTION: 0x00431820
int FeslUnknown_00431810::GetConnectionState() const
{
    if (dispatcher != 0)
    {
        return dispatcher->unk74;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00431830_FUN_00431830.cpp
// FUNCTION: 0x00431830
int FeslUnknown_00431810::vf03()
{
    if (dispatcher != 0)
    {
        return dispatcher->unk78;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00431850_FUN_00431850.cpp
// FUNCTION: 0x00431850
FeslUnknown_00432220 *FeslUnknown_00431810::FUN_00431850()
{
    if (dispatcher != 0)
    {
        return &dispatcher->session->settings;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00431AA0_FUN_00431AA0.cpp
// FUNCTION: 0x00431AA0
void FeslUnknown_00431AA0::FUN_0042C430(unsigned key, int arg)
{
    FeslUnknown_0042C430::FUN_0042C430(key, arg);
}

// From src/ThirdParty_Fesl/0x00431F40_FUN_00431F40.cpp
// Shuts the network down unless the dispatcher was told to keep it.
// FUNCTION: 0x00431F40
void FeslUnknown_00431F10::vf37()
{
    if ((dispatcher->flags12C & 1) == 0)
    {
        int status = DirtySDK::NetConnStatus(0x6f70656e, 0, 0, 0);
        if (status != 0)
        {
            DirtySDK::NetConnShutdown(0);
        }
    }
}

// From src/ThirdParty_Fesl/0x00432C50_FUN_00432C50.cpp
// Tells the connection listeners about the persona list.
// FUNCTION: 0x00432C50
void FeslUnknown_004337B0::vf4C()
{
    FeslUnknown_00431AA0 *owner = static_cast<FeslUnknown_00431AA0 *>(dispatcher);
    void *personas = owner->session->list08;
    FeslUnknown_00433210 *targets = owner->overrideListeners;
    if (targets == 0)
    {
        targets = &owner->listeners;
    }
    targets->FUN_00438090(&ConnectionListener::OnPersonaListReceived, personas);
}

// From src/ThirdParty_Fesl/0x00433310_FUN_00433310.cpp
// Clears a matching listener from the state listeners.
// FUNCTION: 0x00433310
void FeslUnknown_00431810::FUN_00433310(FeslUnknown_0041CC70 *listener)
{
    void *value = listener;
    if (value != 0)
    {
        void **p = stateListeners.entries.first;
        if (p != stateListeners.entries.last)
        {
            for (;;)
            {
                if (*p == value)
                    break;
                ++p;
                if (p != stateListeners.entries.last)
                    continue;
                else
                    return;
            }
            *p = 0;
        }
    }
}

__forceinline FeslUnknown_00431E40::~FeslUnknown_00431E40()
{
    if (record)
    {
        record->FUN_00431710(0, 0);
        Allocator::GetInstance()->vf08_Free(record, 0);
    }
}

// From src/ThirdParty_Fesl/0x00433490_FUN_00433490.cpp
// FUNCTION: 0x00433490 Fesl::FeslUnknown_00431E40::`scalar deleting destructor'
void EmitHandler13Destructor(FeslUnknown_00431E40 *handler)
{
    handler->FeslUnknown_00431E40::~FeslUnknown_00431E40();
}

// From src/ThirdParty_Fesl/0x00433700_FUN_00433700.cpp
// Wraps the receiver and member callback and forwards the request to virtual
// slot 2.
// FUNCTION: 0x00433700
void TransactorImpl::FUN_00433700(FeslUnknown_0041F960 *request, FeslUnknown_00437630 *receiver,
                                  DefinitionCallback method, int flags, int timeout)
{
    MemberCallback callback;
    callback.receiver = receiver;
    memset(callback.storage.words, 0, sizeof(callback.storage.words));
    unsigned words[4];
    memcpy(words, &method, sizeof(method));
    words[2] = callback.storage.words[2];
    words[3] = callback.storage.words[3];
    callback.dispatch = FUN_00431FA0;
    memcpy(callback.storage.words, words, sizeof(words));
    FUN_004305B0(request, callback, (void *)flags, timeout);
}

template <class Receiver>
void TransactorImpl::FUN_00433700(FeslUnknown_0041F960 *request, Receiver *receiver,
                                  void (Receiver::*method)(FeslUnknown_0041F960 *, int), int flags, int timeout)
{
    FUN_004305B0(request, MemberCallback(receiver, method), (void *)flags, timeout);
}

template void TransactorImpl::FUN_00433700<FeslUnknown_004337B0>(FeslUnknown_0041F960 *, FeslUnknown_004337B0 *,
                                                                 void (FeslUnknown_004337B0::*)(FeslUnknown_0041F960 *,
                                                                                                int),
                                                                 int, int);
template void TransactorImpl::FUN_00433700<FeslUnknown_00431E30>(FeslUnknown_0041F960 *, FeslUnknown_00431E30 *,
                                                                 void (FeslUnknown_00431E30::*)(FeslUnknown_0041F960 *,
                                                                                                int),
                                                                 int, int);

// From src/ThirdParty_Fesl/0x00433870_FUN_00433870.cpp
// Frees the session's country entries.
// FUNCTION: 0x00433870
void FeslUnknown_004328C0::OnDeactivate(unsigned)
{
    static_cast<FeslUnknown_00431AA0 *>(dispatcher)->session->countries->FUN_00433800();
}

// From src/ThirdParty_Fesl/0x00433970_FUN_00433970.cpp
// FUNCTION: 0x00433970
FeslUnknown_00431810::FeslUnknown_00431810(FeslUnknown_00431AA0 *owner) : dispatcher(owner)
{
    if (dispatcher != 0)
    {
        dispatcher->overrideListeners = &listeners;
    }
}

// From src/ThirdParty_Fesl/0x004339E0_FUN_004339E0.cpp
// FUNCTION: 0x004339E0
__int64 FeslUnknown_00431810::vf30()
{
    return serverTimeOffset;
}

// From src/ThirdParty_Fesl/0x00433A80_FUN_00433A80.cpp
// FUNCTION: 0x00433A80
FeslUnknown_00431160::Entry *FeslUnknown_00431B50::GetAt(unsigned index)
{
    return (*entries)[index];
}

// From src/ThirdParty_Fesl/0x00433E30_FUN_00433E30.cpp
// FUNCTION: 0x00433E30
void FeslUnknown_00431810::FUN_00433E30(int error, int severity, int category, const char *message)
{
    if (dispatcher)
        dispatcher->FUN_00433B10(error, severity, category, message);
}

// From src/ThirdParty_Fesl/0x00433E40_FUN_00433E40.cpp
// Returns the entry count, or 0 without a vector.
// FUNCTION: 0x00433E40
unsigned FeslUnknown_00431B50::GetCount()
{
    Entries *a = entries;
    if (a != 0)
    {
        return a->size();
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00433E60_FUN_00433E60.cpp
// FUNCTION: 0x00433E60
const char *FeslUnknown_00433E60::GetAt(unsigned index)
{
    return (*strings)[index]->c_str();
}

// From src/ThirdParty_Fesl/0x00433E80_FUN_00433E80.cpp
// Frees the entries (0x00433800), restores the interface table 0x00AE4B64 and
// frees the list with FESL::Free.
// FUNCTION: 0x00433E80 Fesl::FeslUnknown_00431B50::`scalar deleting destructor'
FeslUnknown_00431B50 *Emit_00433E80()
{
    return new FeslUnknown_00431B50;
}
