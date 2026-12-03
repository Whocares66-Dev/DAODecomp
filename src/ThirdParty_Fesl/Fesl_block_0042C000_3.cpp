// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "DirtySDK/TelemApi.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/ConnectionStateNotifier.h"
#include "Fesl/FeslUnknown_00425940.h"
#include "Fesl/FeslUnknown_0042A320.h"
#include "Fesl/SessionSettings.h"
#include "Fesl/SystemService.h"
#include "Fesl/TitleParametersImpl.h"
#include "Fesl/TxnPacket.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <intrin.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef TransactorImpl::Transactions::base_type TransactionVector;
typedef eastl::VectorBase<Fesl::PendingTransaction, TransactorImpl::Transactions::fixed_allocator_type>
    TransactionVectorBase;
typedef eastl::generic_iterator<Fesl::PendingTransaction *, void> TransactionIterator;

template <> void TransactionVector::DoDestroyValues(value_type *first, value_type *last);
template <> Fesl::PendingTransaction *TransactionVectorBase::DoAllocate(size_type n);
template <> void TransactionVectorBase::DoFree(Fesl::PendingTransaction *p, size_type n);
template <>
TransactionIterator eastl::uninitialized_copy_impl<TransactionIterator, TransactionIterator>(TransactionIterator,
                                                                                             TransactionIterator,
                                                                                             TransactionIterator,
                                                                                             eastl::false_type);

static __forceinline Fesl::PendingTransaction *FindPendingTransaction(TransactorImpl *self, int value)
{
    unsigned count = self->transactions.end() - self->transactions.begin();
    unsigned i = 0;
    if (count)
    {
        Fesl::PendingTransaction *start = *reinterpret_cast<Fesl::PendingTransaction *volatile *>(&self->transactions);
        do
        {
            Fesl::PendingTransaction *p = start + i;
            if (p->id == value)
                return p;
            ++i;
        } while (i < count);
    }
    return 0;
}

template <class T> __forceinline const T &maxval(const T &a, const T &b)
{
    return a < b ? b : a;
}
__forceinline char *copyRange(const char *first, const char *last, char *out)
{
    memmove(out, first, last - first);
    return out + (last - first);
}

struct FeslHandler;
void __cdecl FUN_00427480(void *value, Fesl::SystemService *context);
void __cdecl FUN_00427490(void *value, Fesl::SystemService *object);
void __cdecl FUN_0042C2B0(void *arg, FeslHandler *object);
void __cdecl FUN_0042C2C0(void *value, void *userData);

namespace Fesl
{
extern LegacyCommand g_fsysCmdPing;
extern LegacyCommand g_fsysCmdGoodbye;
extern LegacyCommand g_fsysCmdMemCheck;
} // namespace Fesl

struct Wrapper
{
    void Append(const char *);
};

// From src/ThirdParty_Fesl/0x0042E340_FUN_0042E340.cpp
// FUNCTION: 0x0042E340
void TransactorImpl::FUN_0042E340(int value)
{
    FUN_00429F00(FindPendingTransaction(this, value), -0x68);
}

// From src/ThirdParty_Fesl/0x0042E6E0_FUN_0042E6E0.cpp
// FUNCTION: 0x0042E6E0
char **__fastcall FUN_0042E6E0(char **self, void *, const char *first, const char *last)
{
    if (first != last)
    {
        size_t count = last - first;
        size_t length = self[1] - self[0];
        size_t capacity = self[2] - self[0] - 1;
        if (length + count > capacity)
        {
            size_t needed = length + count;
            size_t grown = capacity > 8 ? capacity * 2 : 8;
            size_t n = maxval(grown, needed) + 1;
            char *dst = static_cast<char *>(reinterpret_cast<Fesl::CharBuffer *>(self)->Allocate(n));
            char *end = copyRange(self[0], self[1], dst);
            end = copyRange(first, last, end);
            *end = 0;
            int oldcapacity = self[2] - self[0];
            if (oldcapacity > 1)
                reinterpret_cast<Fesl::IntVector *>(self)->Deallocate(reinterpret_cast<int *>(self[0]), oldcapacity);
            self[0] = dst;
            self[1] = end;
            self[2] = dst + n;
        }
        else
        {
            copyRange(first + 1, last, self[1] + 1);
            self[1][count] = 0;
            *self[1] = *first;
            self[1] += count;
        }
    }
    return self;
}

// From src/ThirdParty_Fesl/0x0042E9D0_FUN_0042E9D0.cpp
// The platform name Hello reports for the hub's title.
static __forceinline const char *ClientPlatform(::ServiceHubImpl *hub)
{
    const char *platform;
    switch (static_cast<const Fesl::TitleInfoImpl *>(
                static_cast<const Fesl::TitleParametersImpl *>(hub->GetTitleParameters())->GetTitleInfo())
                ->platformOverride)
    {
    case 0:
        platform = "PC";
        break;
    case 1:
        platform = "XBOX360";
        break;
    case 2:
        platform = "PS3";
        break;
    default:
        platform = "PC";
    }
    return platform;
}

// This unit calls the packet constructor 0x00424460 but expands the destructor.
__forceinline Fesl::TxnPacket::~TxnPacket()
{
    Reset();
}

// FUNCTION: 0x0042E9D0
void Fesl::SystemService::OnStateChange(int state, TransactorImpl *, int *)
{
    if (state == 3)
    {
        int buffer[64];
        TxnPacket request(reinterpret_cast<unsigned char *>(buffer), 256);
        ::ServiceHubImpl *hub = GetHub();
        unk10 = false;
        unk11 = false;
        TitleInfoImpl *title = static_cast<TitleInfoImpl *>(DAT_00C1DA08->GetTitleInfo());
        const char *clientString = static_cast<ServerInfoImpl *>(DAT_00C1DA08->GetServerInfo())->GetClientString();
        const char *clientType = static_cast<ServerInfoImpl *>(DAT_00C1DA08->GetServerInfo())->GetUnk30();
        const char *locale = DAT_00C1DA20->GetSessionSettings()->locale;
        const char *platform = ClientPlatform(hub);
        Hello(&request, clientString, title->GetSKU(), locale, title->GetClientVersion(), "4.3.7.1.1", platform,
              clientType);
        reinterpret_cast<TransactorImpl *>(vf00())->SendRaw(
            reinterpret_cast<int>(&request), reinterpret_cast<int>(FUN_0042C2B0), reinterpret_cast<int>(this), 10000);
    }
}

static __forceinline void RegisterSystemCommand(TransactorImpl *p, const Fesl::LegacyCommand *cmd,
                                                void(__cdecl *cb)(void *, void *), void *ctx)
{
    p->RegisterCommandHandler(cmd, cb, ctx);
}

// From src/ThirdParty_Fesl/0x0042EB10_FUN_0042EB10.cpp
// FUNCTION: 0x0042EB10
void Fesl::SystemService::RegisterHandlers()
{
    TransactorImpl *p = reinterpret_cast<TransactorImpl *>(vf00());
    p->stateNotifier->AddListener(this, 0);
    RegisterSystemCommand(p, &g_fsysCmdPing, reinterpret_cast<void(__cdecl *)(void *, void *)>(FUN_00427480), this);
    RegisterSystemCommand(p, &g_fsysCmdGoodbye, reinterpret_cast<void(__cdecl *)(void *, void *)>(FUN_00427490), this);
    RegisterSystemCommand(p, &g_fsysCmdMemCheck, FUN_0042C2C0, this);
}

// From src/ThirdParty_Fesl/0x0042ECE0_FUN_0042ECE0.cpp
// FUNCTION: 0x0042ECE0
void Wrapper::Append(const char *s)
{
    typedef char **(__thiscall * AppendFn)(Wrapper *, const char *, const char *);
    reinterpret_cast<AppendFn>(FUN_0042E6E0)(this, s, s + strlen(s));
}

// From src/ThirdParty_Fesl/0x0042ED70_FUN_0042ED70.cpp
// FUNCTION: 0x0042ED70 eastl::vector<Fesl::PendingTransaction,eastl::fixed_vector_allocator<92,128,4,0,1,Fesl::ContainerAllocator> >::reserve
template void TransactionVector::reserve(TransactionVector::size_type count);
