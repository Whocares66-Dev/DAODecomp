// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR
#include <string.h>
#include "Fesl/Allocator.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_00428460.h"
#include "Fesl/FeslUnknown_00431810.h"
#include "Fesl/ConnectionListener.h"
#include "Fesl/FeslUnknown_00431AA0.h"
#include "Fesl/FeslUnknown_00421970.h"
#include "Fesl/FeslUnknown_00432A00.h"
#include "Fesl/FeslUnknown_00432B50.h"
#include "Fesl/FeslUnknown_00433580.h"
#include "Fesl/FeslUnknown_00431E50.h"
#include "Fesl/FeslUnknown_0041CC70.h"
#include "Fesl/FeslUnknown_0041E810.h"
#include "Fesl/FeslUnknown_00435070.h"
#include "Fesl/FeslUnknown_004337B0.h"
#include "Fesl/FeslUnknown_00436AA0.h"
#include "Fesl/FeslUnknown_00437050.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/FeslUnknown_00437920.h"
#include "Fesl/FeslUnknown_004221B0.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"

void operator delete(void *) throw();
extern char DAT_00ADFF52[];
int FUN_0041E7E0(int, int, int);
extern Fesl::FeslUnknown_00431810 *DAT_00C1DA20;
Fesl::FeslUnknown_0041E810 *FUN_0041E850(); // 0x0041E850

// One rejected field of a reply (0x004346A0 hands the array to the listeners' slot 9).
struct FieldError
{
    char *name;
    int error;
};

__forceinline void copyText(char *dst, const char *src)
{
    if (!src)
        *dst = 0;
    else
        strncpy(dst, src, 32);
}
// Initializes fields and copies dates and strings from the source.

// Reads a big-endian four-byte value from the stream.
static __forceinline void ReadBigEndian32(Fesl::FeslUnknown_00436A50 *b, __int64 &value)
{
    if (*(volatile unsigned *)&b->position + 4 > b->capacity)
    {
        b->error = -1004;
        return;
    }
    unsigned char *data = b->data;
    if (b->error == 0)
    {
        value = (__int64)data[b->position++] << 24;
        value |= (__int64)data[b->position++] << 16;
        value |= (__int64)data[b->position++] << 8;
        value |= data[b->position++];
    }
}

using Fesl::ConnectionListener;
using Fesl::FeslUnknown_00431AA0;
using Fesl::FeslUnknown_00433210;

// The listener dispatches resolve to the folded out-of-line bodies (0x00438090, 0x004380E0).
extern template void FeslUnknown_00433210::FUN_00438090<ConnectionListener>(void (ConnectionListener::*)(int), int);
extern template void FeslUnknown_00433210::FUN_00438090<ConnectionListener, void>(void (ConnectionListener::*)(void *),
                                                                                  void *);
extern template void FeslUnknown_00433210::FUN_004380E0<ConnectionListener, int, int, int>(
    void (ConnectionListener::*)(int, int, int), int, int, int);

static __forceinline FeslUnknown_00433210 *ListenersOf(FeslUnknown_00431AA0 *owner)
{
    return owner->overrideListeners ? owner->overrideListeners : &owner->listeners;
}

// Defined before the pragma below: ConnectionListener callbacks keep the one-word form, while the
// handler callbacks after it use two words.
static __forceinline void NotifyAuthFailed(FeslUnknown_00431AA0 *owner, int code)
{
    ListenersOf(owner)->FUN_004380E0(&ConnectionListener::OnAuthFailed, code, 0, 0);
}
static __forceinline void NotifyTermsOfServiceError(FeslUnknown_00431AA0 *owner, int code)
{
    ListenersOf(owner)->FUN_00438090(&ConnectionListener::OnTermsOfServiceError, code);
}
// Slot 19 takes the account (declared without arguments in ConnectionListener).
static __forceinline void NotifyAccountNeedsParent(FeslUnknown_00431AA0 *owner, int account)
{
    ListenersOf(owner)->FUN_00438090(reinterpret_cast<void (ConnectionListener::*)(int)>(&ConnectionListener::vf4C),
                                     account);
}
static __forceinline void NotifyLoginFailed(FeslUnknown_00431AA0 *owner, int code, int count, void *errors)
{
    ListenersOf(owner)->FUN_004380E0(&ConnectionListener::OnLoginFailed, code, count, reinterpret_cast<int>(errors));
}
static __forceinline void NotifyTermsOfServiceReceived(FeslUnknown_00431AA0 *owner, char *text)
{
    ListenersOf(owner)->FUN_00438090(&ConnectionListener::OnTermsOfServiceReceived, static_cast<void *>(text));
}

// The login notice handed to the listeners' slot 1 (0x00434B90 fills it from the session).
struct LoginNotice
{
    char text[1024];
    char name[64];
};

// The login dispatch is expanded inline here (the slot-1 vcall thunk 0x00442700 called per entry).
static __forceinline void NotifyLoginSuccess(FeslUnknown_00433210 *l, void *notice)
{
    void (ConnectionListener::*callback)(void *) = &ConnectionListener::OnLoginSuccess;
    void **p = l->entries.first;
    void **end = l->entries.last;
    ++l->dispatchDepth;
    for (; p != end; ++p)
        if (*p)
            (static_cast<ConnectionListener *>(*p)->*callback)(notice);
    if (l->extraEntry)
        (static_cast<ConnectionListener *>(l->extraEntry)->*callback)(notice);
    --l->dispatchDepth;
}

#pragma pointers_to_members(full_generality, multiple_inheritance)

// From src/ThirdParty_Fesl/0x00434530_FUN_00434530.cpp
// FUNCTION: 0x00434530
void Fesl::FeslUnknown_00432A00::FUN_00434530(FeslUnknown_0041F960 *response, int unused)
{
    if (response->GetStatus() == 0)
    {
        struct
        {
            FeslUnknown_0041F960 *volatile saved;
            int data[8];
        } reply;
        reply.saved = response;
        char *version = (char *)reply.data;
        if (!response->FUN_0041FDE0("version", (unsigned char *)version, 32))
            version[0] = 0;
        int len = strlen(reply.saved->data);
        FeslUnknown_00435070 *current = static_cast<FeslUnknown_00431AA0 *>(dispatcher)->session;
        void *text = current->FUN_004326A0(len);
        if (text)
            reply.saved->FUN_0041FDE0("tos", (unsigned char *)text, len);
        FeslUnknown_00431AA0 *ownerCopy = static_cast<FeslUnknown_00431AA0 *>(dispatcher);
        char *__restrict destination = ownerCopy->unk104;
        strncpy(destination, version, 32);
        FeslUnknown_00431AA0 *owner = static_cast<FeslUnknown_00431AA0 *>(dispatcher);
        FeslUnknown_00435070 *__restrict session = owner->session;
        char *terms = session->termsOfService;
        if (!terms)
            terms = DAT_00ADFF52;
        NotifyTermsOfServiceReceived(owner, terms);
    }
    else
        switch (record.mode)
        {
        case 0: {
            FeslUnknown_00431AA0 *owner = static_cast<FeslUnknown_00431AA0 *>(dispatcher);
            unsigned code = response->GetStatus();
            if (code == 0xa0 || code == 0xa3)
                FUN_0041E7E0(0x41434354, 0x45525252, code);
            NotifyAuthFailed(owner, code);
        }
        break;
        case 1: {
            FeslUnknown_00431AA0 *owner = static_cast<FeslUnknown_00431AA0 *>(dispatcher);
            unsigned code = response->GetStatus();
            if (code == 0xa0 || code == 0xa3)
                FUN_0041E7E0(0x41434354, 0x45525252, code);
            NotifyTermsOfServiceError(owner, code);
        }
        break;
        }
}

// From src/ThirdParty_Fesl/0x004346A0_FUN_004346A0.cpp
// FUNCTION: 0x004346A0
int Fesl::FeslUnknown_00432B50::FUN_004346A0(FeslUnknown_0041F960 *response)
{
    bool dispatch;
    struct
    {
        int error;
        int result;
    } status;
    FeslUnknown_00421970 fields(response);
    int count = 0;
    status.error = 0;
    dispatch = true;
    status.result = 0x15;
    struct Storage
    {
        int names[32];
        char *allocated[32];
        FieldError pairs[32];
    } storage;
    char *names = (char *)storage.names;
    clearText = false;
    while (fields.FUN_00421970(names, &status.error, 128))
    {
        if (!_stricmp(names, "parentalEmail"))
            clearText = true;
        else if (!_stricmp(names, "dob"))
        {
            if (status.error == 15)
            {
                clearText = true;
                dispatch = false;
                break;
            }
            if (status.error == 16)
            {
                status.result = -165;
                dispatch = false;
                break;
            }
        }
        int len = strlen(names) + 1;
        char *p = (char *)Fesl::Allocator::GetInstance()->vf07_Allocate(len, 2);
        storage.allocated[count] = p;
        char *src = names;
        char *dst = p;
        char ch;
        do
        {
            ch = *src++;
            *dst++ = ch;
        } while (ch);
        storage.pairs[count].name = p;
        storage.pairs[count].error = status.error;
        if (++count >= 32)
            break;
    }
    if (clearText)
    {
        FeslUnknown_00431AA0 *owner = static_cast<FeslUnknown_00431AA0 *>(dispatcher);
        int account = reinterpret_cast<int>(owner->session->account);
        NotifyAccountNeedsParent(owner, account);
    }
    if (dispatch)
    {
        int result = status.result;
        if (result == 0xa0 || result == 0xa3)
            FUN_0041E7E0(0x41434354, 0x45525252, result);
        NotifyLoginFailed(static_cast<FeslUnknown_00431AA0 *>(dispatcher), result, count, storage.pairs);
    }
    for (int i = 0; i < count; i++)
        Fesl::Allocator::GetInstance()->vf08_Free(storage.allocated[i], 2);
    return status.result;
}

// Handler 14's state listener: a failed theater connection reports the error; once the connection the hub uses is
// up (status 3), the dispatcher takes over listening to it.
// From src/ThirdParty_Fesl/0x00434AF0_FUN_00434AF0.cpp
// FUNCTION: 0x00434AF0
void Fesl::FeslUnknown_00431E50::OnValueChanged(int value, int context, int arg)
{
    ServiceHubImpl *hub = DAT_00C1D9E4;
    if (!value)
    {
        const int *error = reinterpret_cast<const int *>(arg);
        int code = -201;
        if (error)
            code = *error;
        static_cast<FeslUnknown_00431AA0 *>(dispatcher)->FUN_00433B10(code, 2, 5, "");
    }
    else if (value == 3 && reinterpret_cast<int>(hub->unkF4) == context)
    {
        pending = true;
        hub->unkF4->unk33C0->FUN_00423580(this);
        ConnectionStateListener *owner = static_cast<FeslUnknown_00431AA0 *>(dispatcher);
        TransactorImpl *transactor = hub->unkF4;
        transactor->unk33C0->FUN_00423550(reinterpret_cast<FeslUnknown_004235B0Listener *>(owner),
                                          reinterpret_cast<int>(transactor));
    }
}

// From src/ThirdParty_Fesl/0x00434B90_FUN_00434B90.cpp
// FUNCTION: 0x00434B90
void Fesl::FeslUnknown_00433580::vf0C()
{
    bool ok = true;
    FeslUnknown_00433210 *c = DAT_00C1DA20->GetStateListeners();
    unsigned i = 0;
    while (ok && i < c->FUN_00433250())
    {
        FeslUnknown_0041CC70 *item = static_cast<FeslUnknown_0041CC70 *>(c->entries.first[i]);
        int state = item->vf24();
        if (state == 5)
        {
            FeslUnknown_00431AA0 *m = static_cast<FeslUnknown_00431AA0 *>(dispatcher);
            int x = item->vf2C();
            m->FUN_00433B10(x, 2, 5, "");
            return;
        }
        ok = state == 3 || state == 4;
        if (!ok)
            item->vf20(reinterpret_cast<void *>(FUN_0041E850()->GetTickCount()));
        ++i;
    }
    if (!ok)
        return;
    static_cast<FeslUnknown_00431AA0 *>(dispatcher)->unk74 = 5;
    dispatcher->FUN_0042C430(17, 0);
    char *src = static_cast<FeslUnknown_00431AA0 *>(dispatcher)->session->text46C;
    if (*src)
    {
        LoginNotice e;
        char *name = static_cast<FeslUnknown_00431AA0 *>(dispatcher)->session->name86C;
        strncpy(e.text, src, 1024);
        if (name)
            strncpy(e.name, name, 64);
        else
            e.name[0] = 0;
        FeslUnknown_00431AA0 *m = static_cast<FeslUnknown_00431AA0 *>(dispatcher);
        NotifyLoginSuccess(m->overrideListeners ? m->overrideListeners : &m->listeners, &e);
    }
    else
    {
        FeslUnknown_00433210 *l = static_cast<FeslUnknown_00431AA0 *>(dispatcher)->overrideListeners;
        if (!l)
            l = &static_cast<FeslUnknown_00431AA0 *>(dispatcher)->listeners;
        NotifyLoginSuccess(l, 0);
    }
}
// From src/ThirdParty_Fesl/0x00435840_FUN_00435840.cpp
// FUNCTION: 0x00435840
void Fesl::FeslUnknown_004337B0::FUN_00435840(const char *text)
{
    if (!nameTransaction)
    {
        char *dest = name;
        if (!text)
            *dest = 0;
        else
            strncpy(dest, text, 64);
        int buffer[64];
        FeslUnknown_0041F960 request((unsigned char *)buffer, 256);
        static_cast<FeslUnknown_00428460 *>(static_cast<FeslUnknown_00431AA0 *>(dispatcher)->hub->services[0])
            ->vf4C(&request, text);
        void (FeslUnknown_004337B0::*method)(FeslUnknown_0041F960 *, int) = &FeslUnknown_004337B0::FUN_00434950;
        int zero = 0;
        FeslUnknown_00428460 *account =
            static_cast<FeslUnknown_00428460 *>(static_cast<FeslUnknown_00431AA0 *>(dispatcher)->hub->GetService0());
        reinterpret_cast<TransactorImpl *>(account->vf00())->FUN_00433700(&request, this, method, zero, 10000);
        nameTransaction = request.GetUnk24();
    }
}

// From src/ThirdParty_Fesl/0x00436290_FUN_00436290.cpp
// FUNCTION: 0x00436290
void Fesl::FeslUnknown_00431810::AddConnectionListener(ConnectionListener *listener)
{
    if (listener != 0)
        listeners.FUN_00440390(listener);
}

// From src/ThirdParty_Fesl/0x00436B80_FUN_00436B80.cpp
// FUNCTION: 0x00436B80
void Fesl::FeslUnknown_00436AA0::FUN_00436B80(unsigned *out)
{
    __int64 value = 0;
    ReadBigEndian32(stream, value);
    *out = (unsigned)value;
}

// From src/ThirdParty_Fesl/0x00436D30_FUN_00436D30.cpp
// FUNCTION: 0x00436D30
void Fesl::FeslUnknown_00436AA0::FUN_00436D30(const char *text, unsigned length)
{
    unsigned savedCapacity = stream->capacity;
    unsigned savedPosition = stream->position;
    int size = length;
    if (size < 0)
        stream->Write((unsigned)(size + 0x80000000u), 4);
    else
        stream->Write((__int64)size + 0x80000000i64, 4);
    stream->WriteBytes(text, size);
    if (stream->error)
    {
        if (savedPosition > (unsigned)stream->unk40C)
            stream->error = -1002;
        else
            stream->position = savedPosition;
        if (savedCapacity > (unsigned)stream->unk40C)
            stream->error = -1002;
        else
            stream->capacity = savedCapacity;
    }
}

// From src/ThirdParty_Fesl/0x00437150_FUN_00437150.cpp
// FUNCTION: 0x00437150
void Fesl::FeslUnknown_00437050::vf1C()
{
    FeslUnknown_00438280<FeslUnknown_00436F30> *list = &awards;
    for (int i = 0; i < (int)list->Count(); ++i)
        list->At(i)->vf2C();
}

// From src/ThirdParty_Fesl/0x004373A0_FUN_004373A0.cpp
// Orders two named entries by name, ignoring case (the default comparator of the named lists).
// FUNCTION: 0x004373A0
int FUN_004373A0(Fesl::FeslUnknown_00437190 *left, Fesl::FeslUnknown_00437190 *right)
{
    return _stricmp(left->GetName(), right->GetName());
}

// From src/ThirdParty_Fesl/0x004373D0_FUN_004373D0.cpp
// FUNCTION: 0x004373D0
Fesl::FeslUnknown_00437920::FeslUnknown_00437920(const FeslUnknown_004221B0 *record)
{
    // The record's first four dwords are an owner (its constructor clears them as Owner() does).
    owner = *reinterpret_cast<const AchievementService::Owner *>(&record->unk00);
    copyText(group, record->text10);
    from = record->date50;
    copyText(name, record->text30);
    unk28 = record->unk68;
    to = record->date5C;
}
