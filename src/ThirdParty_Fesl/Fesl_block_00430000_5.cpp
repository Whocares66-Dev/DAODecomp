// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include <intrin.h>
#include <string.h>
#include "DirtySDK/NetConn.h"
#include "ErrorQueue.h"
#include "Fesl/Allocator.h"
#include "Fesl/Debug.h"
#include "Fesl/FeslUnknown_0041CB10.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_004235B0.h"
#include "Fesl/FeslUnknown_00431710.h"
#include "Fesl/FeslUnknown_00431810.h"
#include "Fesl/FeslUnknown_00431AA0.h"
#include "Fesl/FeslUnknown_00431B50.h"
#include "Fesl/FeslUnknown_00431D70.h"
#include "Fesl/FeslUnknown_00431ED0.h"
#include "Fesl/FeslUnknown_00432220.h"
#include "Fesl/FeslUnknown_00435070.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"

#pragma intrinsic(_ReadWriteBarrier)

extern Fesl::Debug *DAT_00C1D9E8;

// From src/ThirdParty_Fesl/0x00430840_TransactorImpl_Nonblock.cpp
// FUNCTION: 0x00430840
void TransactorImpl::Nonblock(Fesl::FeslUnknown_0041F960 *request, const Fesl::MemberCallback *callback,
                              const void *payload, unsigned size, int timeout)
{
    if (!callback->dispatch && !callback->storage.words[0])
    {
        FUN_00430720(request);
        return;
    }

    volatile unsigned length = size;
    if (size > 16)
    {
        length = 16;
        DAT_00C1D9E8->Printf(0,
                             "TransactorImpl::Nonblock exceeded max payload size, "
                             "payload truncated from %d down to %d bytes\n",
                             size, 16);
    }
    const FeslCallback &queued = *reinterpret_cast<const FeslCallback *>(callback);
    if (request->GetStatusValue())
    {
        errors.AddNewErrorCase(-0x67, queued, payload, length);
        return;
    }

    int owner = request->GetUnk28();
    if (owner != unk33C0->GetValue())
    {
        errors.AddNewErrorCase(-0x69, queued, payload, length);
    }
    else
    {
        Fesl::FeslUnknown_00422640 *transaction = FUN_0042FC80();
        FUN_004209F0(transaction, timeout);
        transaction->statusCallback = *callback;
        transaction->unk4C = length;
        memcpy(transaction->payload, payload, transaction->unk4C);
        transaction->state = 1;

        transactionTransport->vf04(request, transaction->id);
        request->SetUnk24(transaction->id);
        request->SetFlags(transactionTransport->vf18(request, 1, 0));

        transaction->debugError = Fesl::FUN_00425C00()->vf24(
            reinterpret_cast<int>(request), reinterpret_cast<int>(transactionTransport->vf14(DAT_00C1D9E4, request)));
        if (!transaction->debugError)
        {
            if (FUN_0042FB90(request, "->N"))
                errors.AddNewErrorCase(-0x6f, queued, payload, length);
        }
        else
        {
            ++submittedTransactionCount;
            return;
        }
    }
    _ReadWriteBarrier();
}

// From src/ThirdParty_Fesl/0x00431ED0_FUN_00431ED0.cpp
// FUNCTION: 0x00431ED0
void Fesl::FeslUnknown_00431ED0::vf1C()
{
    static_cast<FeslUnknown_00431AA0 *>(dispatcher)->unk12A = true;
    dispatcher->FUN_0042C430(7, 0);
}

// From src/ThirdParty_Fesl/0x004321C0_FUN_004321C0.cpp
// FUNCTION: 0x004321C0
Fesl::FeslUnknown_00431D70::FeslUnknown_00431D70(int mode, const FeslUnknown_004311F0 &data, bool unk4B4, int unk4B8)
    : type(4)
{
    this->data = data;
    int last = *(volatile int *)&unk4B8;
    int first = mode;
    bool flag = unk4B4;
    *(volatile int *)&this->unk4B8 = last;
    *(volatile char *)&countryCode[0] = 0;
    *(volatile int *)&this->mode = first;
    *(volatile bool *)&this->unk4B4 = flag;
}

// From src/ThirdParty_Fesl/0x00432220_FUN_00432220.cpp
// FUNCTION: 0x00432220
Fesl::FeslUnknown_00432220 &Fesl::FeslUnknown_00432220::operator=(const FeslUnknown_00432220 &other)
{
    mode = other.mode;
    flags = other.flags;
    const char *src = other.names.text;
    char *dst = names.text;
    if (!src)
        *dst = 0;
    else
        strncpy(dst, src, 0x400);
    src += 0x400;
    dst += 0x400;
    if (!src)
        *dst = 0;
    else
        strncpy(dst, src, 0x40);
    enabled = other.enabled;
    unk449 = other.unk449;
    for (int i = 0; i < 16; ++i)
        locale[i] = other.locale[i];
    return *this;
}

// From src/ThirdParty_Fesl/0x004322F0_FUN_004322F0.cpp
// FUNCTION: 0x004322F0
Fesl::FeslUnknown_00432220::FeslUnknown_00432220(const char *locale, int mode, int flags,
                                                 const FeslUnknown_00431300 *names)
{
    this->mode = mode;
    this->flags = flags;
    char *p = this->names.text;
    p[0] = 0;
    p[0x400] = 0;
    enabled = 0;
    unk449 = 0;
    if (names)
        this->names = *names;
    char *dst = this->locale;
    *dst = 0;
    if (!locale)
    {
        *dst = (char)(int)locale;
        return;
    }
    strncpy(dst, locale, 0x10);
}

// From src/ThirdParty_Fesl/0x00432360_FUN_00432360.cpp
// FUNCTION: 0x00432360
Fesl::FeslUnknown_00431710::FeslUnknown_00431710(const char *name, bool flag, const char **strings, int count)
{
    this->flag = flag;
    this->strings = 0;
    stringCount = 0;
    if (name != 0)
    {
        strncpy(this->name, name, 0x3f);
        this->name[0x3f] = 0;
    }
    FUN_00431710(strings, count);
}

// From src/ThirdParty_Fesl/0x004323B0_FUN_004323B0.cpp
// FUNCTION: 0x004323B0
Fesl::FeslUnknown_00431710::~FeslUnknown_00431710()
{
    FUN_00431710(0, 0);
}

// From src/ThirdParty_Fesl/0x004323C0_FUN_004323C0.cpp
// FUNCTION: 0x004323C0
void Fesl::FeslUnknown_00431810::FUN_004323C0()
{
    if (dispatcher)
    {
        if (!(dispatcher->flags12C & 2))
            DirtySDK::NetConnIdle();
        FeslUnknown_0041D430 *handler = dispatcher->activeHandler;
        if (handler)
            handler->vf0C();
    }
    vf40();
}

// From src/ThirdParty_Fesl/0x00432440_FUN_00432440.cpp
// FUNCTION: 0x00432440
void Fesl::FeslUnknown_00431810::vf07(const char *text)
{
    if (dispatcher)
    {
        char *dst = dispatcher->session->unk8AC;
        if (!text)
        {
            *dst = 0;
        }
        else
        {
            strncpy(dst, text, 0x80);
        }
        dispatcher->activeHandler->vf18();
    }
}

// From src/ThirdParty_Fesl/0x004324B0_FUN_004324B0.cpp
// FUNCTION: 0x004324B0
void Fesl::FeslUnknown_00431810::vf12()
{
    FeslUnknown_00431AA0 *owner = dispatcher;
    if (owner)
        owner->activeHandler->vf24();
}

// From src/ThirdParty_Fesl/0x00432570_FUN_00432570.cpp
// FUNCTION: 0x00432570
void Fesl::FeslUnknown_00431810::vf18()
{
    FeslUnknown_00431AA0 *owner = dispatcher;
    if (owner)
        owner->activeHandler->vf30();
}

// From src/ThirdParty_Fesl/0x004325C0_FUN_004325C0.cpp
// FUNCTION: 0x004325C0
void Fesl::FeslUnknown_00431810::vf19(int value)
{
    FeslUnknown_00431AA0 *owner = dispatcher;
    if (owner)
        owner->activeHandler->vf38(0, 0, value, 0);
}

// Frees each entry, the vector's storage and the vector.
// From src/ThirdParty_Fesl/0x00433800_FUN_00433800.cpp
// FUNCTION: 0x00433800
void Fesl::FeslUnknown_00433800::FUN_00433800()
{
    if (entries)
    {
        for (Entries::iterator it = entries->begin(), end = entries->end(); it != end; ++it)
            Allocator::GetInstance()->vf08_Free(*it, 0);
        entries->~Entries();
        Allocator::GetInstance()->vf08_Free(entries, 0);
        entries = 0;
    }
}

// Clears the dispatcher's listener override, then destroys the two listener lists and the two date-times.
// From src/ThirdParty_Fesl/0x004339F0_FUN_004339F0.cpp
// FUNCTION: 0x004339F0
Fesl::FeslUnknown_00431810::~FeslUnknown_00431810()
{
    if (dispatcher)
        dispatcher->overrideListeners = 0;
}

// From src/ThirdParty_Fesl/0x00433DE0_FUN_00433DE0.cpp
// FUNCTION: 0x00433DE0 Fesl::FeslUnknown_00431810::`scalar deleting destructor'
