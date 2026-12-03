// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/ListenerSlot.h"
#include "DirtySDK/NetConn.h"
#include "Fesl/ConnectionListener.h"
#include <string.h>
#include "Fesl/FeslDate.h"
#include "Fesl/TxnPacket.h"
#include <stdlib.h>
#include <intrin.h>
#include <stddef.h>
#include <stdio.h>
#include <new>
#include "ServiceHubImpl.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/Allocator.h"
#include "Fesl/LoginReply.h"
#include "Fesl/LoginActivation.h"
#include "Fesl/CountryActivation.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/ConnectionState7.h"
#include "Fesl/ConnectionState12.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/ConnectionSession.h"
#include "Fesl/StateHandler.h"
#include "Fesl/AccountInfo.h"
#include "Fesl/CountryTable.h"
#include "Fesl/TextList.h"
#include "Fesl/UserManagerImpl.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/FeslUnknown_00434E40.h"
#include <EASTL/internal/hashtable.h>

#pragma intrinsic(_ReadWriteBarrier)

ServiceHubImpl *FUN_0041E250();
int FUN_0041E7E0(int, int, int);
void FUN_00433800();
__int64 FUN_00420BC0(short *, unsigned int);
void __cdecl operator delete(void *) throw();

namespace Fesl
{
__forceinline AccountInfo::~AccountInfo()
{
}
__forceinline NameRequest::~NameRequest()
{
    SetStrings(0, 0);
}
} // namespace Fesl

struct LoginStateHelper : Fesl::ConnectionState7
{
    void FUN_00433F90(Fesl::TxnPacket *);
};

typedef struct
{
    int data[36];
} Item;
typedef Fesl::FeslUnknown_00434E40 Vec;

struct FeslStream
{
    virtual int vfn0();
    virtual int Read(void *buf, int a, int b);
};

struct FeslHolder
{
    int pad0;
    FeslStream *stream;
    int FUN_00436AC0(void *buf);
};

struct FeslBuffer
{
    int pad0;
    unsigned char *data;
    int pad8[256];
    unsigned capacity;
    int maxCapacity;
    unsigned position;
    int error;
};
struct FeslReader
{
    int pad0;
    FeslBuffer *buffer;
};
__forceinline void ReadValue(FeslBuffer *b, __int64 &value)
{
    if (*(volatile unsigned *)&b->position + 2 > b->capacity)
    {
        b->error = -1004;
        return;
    }
    unsigned char *data = b->data;
    if (b->error == 0)
    {
        value = (__int64)data[b->position++] << 8;
        value |= data[b->position++];
    }
}

struct TextWriter
{
    void FUN_00436D30(const char *, unsigned int);
    void WriteString(const char *);
};

struct FeslBlock16
{
    int a;
    int b;
    int c;
    int d;
};

struct FeslState
{
    char pad0[0x48];
    FeslBlock16 data48;
};

template <class Entries>
static __forceinline void AppendEntriesLoop(Fesl::GroupMap::iterator cursor, Entries *, char *out, int *storage)
{
    typename Entries::iterator entry = cursor->second.entries.begin();
    typename Entries::iterator endEntry = cursor->second.entries.end();
    typename Entries::iterator cursorEntry = entry;
    for (; entry != endEntry; ++entry, ++cursorEntry)
    {
        if (cursorEntry->second.binary)
        {
            sprintf((char *)storage, "%s;%s;%d@", cursorEntry->second.key, cursorEntry->second.name,
                    cursorEntry->second.count);
            strcat(out + 0x80, (char *)storage);
        }
    }
}

template <class Entries>
static __forceinline void CountEntriesLoop(Fesl::GroupMap::const_iterator cursor, const Entries *, int &n)
{
    typename Entries::const_iterator it = cursor->second.entries.begin();
    typename Entries::const_iterator end = cursor->second.entries.end();
    for (; it != end; ++it)
    {
        if (it->second.binary)
            ++n;
    }
}

// From src/ThirdParty_Fesl/0x004341F0_FUN_004341F0.cpp
// Handles the result of a login request and forwards status notifications.
// FUNCTION: 0x004341F0
void Fesl::ConnectionState7::FUN_004341F0(TxnPacket *input, int unused)
{
    struct Work
    {
        int words[0x510 / sizeof(int)];
    } work;
    pendingRequestId = 0;
    int *state = &static_cast<ConnectionStateMachine *>(dispatcher)->session->settings.mode;
    if (input->GetStatus() == 0)
    {
        LoginReply &msg = *reinterpret_cast<LoginReply *>(&work);
        new (&msg) LoginReply(input);
        ConnectionSession *inner =
            (ConnectionSession *volatile &)static_cast<ConnectionStateMachine *>(dispatcher)->session;
        char *dst = inner->text46C;
        __assume(dst != 0);
        strncpy(dst, msg.encryptedLoginInfo, 1024);
        UserManagerImpl *users = static_cast<UserManagerImpl *>(FUN_0041E250()->GetManager5());
        users->FUN_00442580(msg.nuid, msg.userId);
        char *dst2 = static_cast<ConnectionStateMachine *>(dispatcher)->sessionText;
        __assume(dst2 != 0);
        strncpy(dst2, msg.lkey, 128);
        if (!static_cast<ConnectionStateMachine *>(dispatcher)->authBypassed)
        {
            ConnectionSession *session = reinterpret_cast<ConnectionSession *>(reinterpret_cast<char *>(state) - 0x10);
            if (session->settings.names.shortText[0])
            {
                ConnectionState12::Activation activation(2);
                const char *p = session->settings.names.shortText;
                if (!p)
                    activation.name[0] = 0;
                else
                    strncpy(activation.name, p, 64);
                dispatcher->EnterState(12, reinterpret_cast<int>(&activation));
                return;
            }
            if (*state == 0 || *state == 1)
            {
                FUN_00433F20(-220);
                return;
            }
        }
        dispatcher->EnterState(12, 0);
        return;
    }
    if (input->GetStatus() == 120)
    {
        LoginActivation &out = *reinterpret_cast<LoginActivation *>(&work);
        new (&out) LoginActivation(data.text04, data.text84, data.textA4, data.encrypted);
        dispatcher->EnterState(8, reinterpret_cast<int>(&out));
        return;
    }
    if (input->GetStatus() == 260)
    {
        CountryActivation &out = *reinterpret_cast<CountryActivation *>(&work);
        new (&out) CountryActivation(0, data, false, 0);
        dispatcher->EnterState(10, reinterpret_cast<int>(&out));
        return;
    }
    if (!FUN_00433F20(input->GetStatus()))
    {
        if (input->GetStatus() == 21)
        {
            static_cast<LoginStateHelper *>(this)->FUN_00433F90(input);
            return;
        }
        ConnectionStateMachine *t = static_cast<ConnectionStateMachine *>(dispatcher);
        unsigned code = input->GetStatus();
        if (code == 160 || code == 163)
            FUN_0041E7E0(0x41434354, 0x45525252, code);
        ListenerList *p = t->GetListeners();
        p->FUN_004380E0((ListenerList::Callback3)Fesl::ListenerSlot(&ConnectionListener::OnAuthFailed), code, 0, 0);
    }
}

// From src/ThirdParty_Fesl/0x00435250_FUN_00435250.cpp
// Polls connection status and reports connection or error state.
// FUNCTION: 0x00435250
Fesl::ConnectionStateMachine::~ConnectionStateMachine()
{
    typedef eastl::hashtable<unsigned, eastl::pair<const unsigned, Fesl::StateHandler *>, eastl::allocator,
                             eastl::use_first<eastl::pair<const unsigned, Fesl::StateHandler *> >,
                             eastl::equal_to<unsigned>, eastl::hash<unsigned>, eastl::mod_range_hashing,
                             eastl::default_ranged_hash, eastl::prime_rehash_policy, false, false, true>
        StateHandlerTable;
    StateHandlerTable *m = reinterpret_cast<StateHandlerTable *>(&table);
    for (StateHandlerTable::iterator it = m->begin(); it != m->end(); ++it)
    {
        if (it->second)
            delete it->second;
    }
    Fesl::ConnectionSession *h = session;
    if (h)
    {
        h->Reset();
        delete h->account;
        delete h->countries;
        delete h->list04;
        delete h->list08;
        FESL::Free(h, 0x930);
    }
}

// From src/ThirdParty_Fesl/0x004359F0_FUN_004359F0.cpp
// Copies an item into allocated storage and appends it to the collection.
// FUNCTION: 0x004359F0
void __fastcall FUN_004359F0(Vec **self, void *, Item *source)
{
    if (!*self)
    {
        FUN_00433800();
        if (!*self)
        {
            Vec *p = (Vec *)Fesl::Allocator::GetInstance()->vf07_Allocate(16, 0);
            *self = p;
            if (p)
            {
                struct VecInit
                {
                    int *first, *last, *end;
                    eastl::allocator allocator;
                    __forceinline VecInit() : first(0), last(0), end(0), allocator("EASTL vector")
                    {
                    }
                };
                new (p) VecInit;
            }
        }
    }
    Item *p = (Item *)Fesl::Allocator::GetInstance()->vf07_Allocate(0x90, 0);
    Item *volatile copy = p;
    if (p)
        memset(p, 0, 0x90);
    *p = *source;
    Vec *v = *self;
    if (v->last < v->end)
    {
        int *at = v->last++;
        if (at)
            *at = (int)p;
    }
    else
        v->FUN_00434ED0(v->last, *(const int *)&copy);
}

// From src/ThirdParty_Fesl/0x00436AC0_FUN_00436AC0.cpp
// FUNCTION: 0x00436AC0
int FeslHolder::FUN_00436AC0(void *buf)
{
    return stream->Read(buf, 0, 4);
}

// From src/ThirdParty_Fesl/0x00436AE0_FUN_00436AE0.cpp
// Reads a big-endian two-byte value from the buffer.
// FUNCTION: 0x00436AE0
void __fastcall ReadUInt16(FeslReader *self, void *, unsigned short *out)
{
    __int64 value = 0;
    ReadValue(self->buffer, value);
    *out = (unsigned short)value;
}

// From src/ThirdParty_Fesl/0x00436E40_FUN_00436E40.cpp
// Passes a string and its length to the underlying operation.
// FUNCTION: 0x00436E40
void TextWriter::WriteString(const char *s)
{
    if (!s)
    {
        FUN_00436D30(s, 0);
        return;
    }
    FUN_00436D30(s, strlen(s));
}

// From src/ThirdParty_Fesl/0x00436E80_FUN_00436E80.cpp
// Returns true when the object from FUN_0041E260 has virtual type 5 or 4.
// FUNCTION: 0x00436E80
bool FUN_00436E80()
{
    if (FUN_0041E260())
    {
        if (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4)
            return true;
    }
    return false;
}

// From src/ThirdParty_Fesl/0x00436EC0_FUN_00436EC0.cpp
// Copies 16 bytes from src into offset +0x48 of self when src is non-null.
// FUNCTION: 0x00436EC0
void __fastcall FUN_00436EC0(FeslState *self, int, const FeslBlock16 *src)
{
    if (src != 0)
    {
        self->data48 = *src;
    }
}

// From src/ThirdParty_Fesl/0x00437C80_FUN_00437C80.cpp
// Appends active entries to the output and writes their checksum.
// FUNCTION: 0x00437C80
void Fesl::AchievementManagerImpl::PrimarySlot18(char *out, unsigned int size)
{
    int storage[24];
    if (out && size > 0x80)
    {
        out[0x80] = 0;
        GroupMap::iterator group = groups.begin();
        GroupMap::iterator end = groups.end();
        GroupMap::iterator cursor = group;
        for (; group != end; ++group, ++cursor)
        {
            AppendEntriesLoop(cursor, &cursor->second.entries, out, storage);
        }
        __int64 checksum = FUN_00420BC0((short *)(out + 0x80), strlen(out + 0x80));
        sprintf(out, "%d;%I64d", 3, checksum);
    }
}

// From src/ThirdParty_Fesl/0x00437DC0_FUN_00437DC0.cpp
// Counts flagged items across all groups; returns the byte size needed (0x80 + 0x60 each) or 0.
// FUNCTION: 0x00437DC0
int Fesl::AchievementManagerImpl::PrimarySlot1C() const
{
    int count = 0;
    GroupMap::const_iterator g = groups.begin();
    GroupMap::const_iterator end = groups.end();
    GroupMap::const_iterator cursor = g;
    for (; g != end; ++g, ++cursor)
        CountEntriesLoop(cursor, &cursor->second.entries, count);
    int size = count * 0x60;
    if (size != 0)
        return size + 0x80;
    return 0;
}
