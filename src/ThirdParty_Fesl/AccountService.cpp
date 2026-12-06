// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AccountService.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/FeslDate.h"
#include "ServiceHubImpl.h"
#include "Fesl/LegacyCommand.h"
#include "DirtySDK/TagField.h"
#include <string.h>
#include <stdio.h>
#include <new>
#include <EASTL/fixed_vector.h>
#include "Fesl/ContainerAllocator.h"
#include "Fesl/TagFieldReader.h"
#include "Fesl/AchievementGroupDefinition.h"
#include "Fesl/NextChunkReader.h"
#include "Fesl/PendingTransaction.h"
#include "Fesl/Debug.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/TheaterService.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/CriticalSection.h"
#include "Fesl/DomainPartition.h"
#include "Fesl/SystemService.h"
#include "Fesl/HelloResponse.h"

static __forceinline bool ReadTxn(Fesl::TxnPacket *fields, char *buffer)
{
    const char *txn = fields->Find("TXN");
    if (txn)
    {
        DirtySDK::TagFieldGetString(txn, buffer, 32, "");
        return true;
    }
    return false;
}

__forceinline Fesl::AccountService::AccountService(ServiceHubImpl *hub) : HubService(hub)
{
    FUN_004216B0();
}

typedef eastl::VectorBase<
    int, eastl::fixed_vector_allocator<sizeof(int), 32, sizeof(int), 0, true, Fesl::ContainerAllocator> >
    FeslIntVectorBase;
typedef eastl::fixed_vector<Fesl::PendingTransaction, 128, true, Fesl::ContainerAllocator>::base_type
    FeslTransactionVector;
typedef eastl::VectorBase<
    Fesl::PendingTransaction,
    eastl::fixed_vector_allocator<sizeof(Fesl::PendingTransaction), 128, 4, 0, true, Fesl::ContainerAllocator> >
    FeslTransactionVectorBase;

void FUN_00422CF0(Fesl::DomainPartition *, Fesl::TxnPacket *);
struct FeslWrapper
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void *f3();
};
extern Fesl::GlobalCriticalSection DAT_00BF1DD4;
struct FeslConnection
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5(char *, int);
    virtual void f6(char *, int);
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10(char *);
};
struct FeslTimer
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6(int);
};
struct FeslState
{
    char pad0[4];
    FeslConnection *connection;
    char pad8[0xd4];
    FeslTimer *timer;
};
struct FeslManager
{
    virtual void f0();
    virtual void f1();
    virtual void f2(int, int);
};
__forceinline void Notify(FeslManager *m)
{
    m->f2(4, 0);
}
struct FeslRoot
{
    char pad[0x33c0];
    FeslManager *manager;
};
struct FeslHandler
{
    virtual FeslRoot *f0();
    FeslWrapper wrapper;
    char pad[8];
    bool initialized, enabled;
    void HandleHelloResponse(Fesl::TxnPacket *);
};

namespace Fesl
{
char g_acctCommandsInitialized;
const char *g_acctDomain = "acct";
LegacyCommand g_acctCmdNuLogin = {"", 0, 0};
LegacyCommand g_acctCmdNuAddAccount = {"", 0, 0};
LegacyCommand g_acctCmdNuAddPersona = {"", 0, 0};
LegacyCommand g_acctCmdNuDisablePersona = {"", 0, 0};
LegacyCommand g_acctCmdGetCountryList = {"", 0, 0};
LegacyCommand g_acctCmdNuGetTos = {"", 0, 0};
LegacyCommand g_acctCmdNuCreateEncryptedToken = {"", 0, 0};
LegacyCommand g_acctCmdNuSuggestPersonas = {"", 0, 0};
LegacyCommand g_acctCmdNuLoginPersona = {"", 0, 0};
LegacyCommand g_acctCmdNuUpdatePassword = {"", 0, 0};
LegacyCommand g_acctCmdNuGetAccount = {"", 0, 0};
LegacyCommand g_acctCmdNuGetAccountByNuid = {"", 0, 0};
LegacyCommand g_acctCmdNuGetAccountByPS3Ticket = {"", 0, 0};
LegacyCommand g_acctCmdNuGetPersonas = {"", 0, 0};
LegacyCommand g_acctCmdNuUpdateAccount = {"", 0, 0};
LegacyCommand g_acctCmdGameSpyPreAuth = {"", 0, 0};
LegacyCommand g_acctCmdNuXBL360Login = {"", 0, 0};
LegacyCommand g_acctCmdNuXBL360AddAccount = {"", 0, 0};
LegacyCommand g_acctCmdNuPS3Login = {"", 0, 0};
LegacyCommand g_acctCmdNuPS3AddAccount = {"", 0, 0};
LegacyCommand g_acctCmdTransactionException = {"", 0, 0};
LegacyCommand g_acctCmdNuLookupUserInfo = {"", 0, 0};
LegacyCommand g_acctCmdNuSearchOwners = {"", 0, 0};
LegacyCommand g_acctCmdGetTelemetryToken = {"", 0, 0};
LegacyCommand g_acctCmdNuGetEntitlements = {"", 0, 0};
LegacyCommand g_acctCmdNuGetEntitlementCount = {"", 0, 0};
LegacyCommand g_acctCmdNuEntitleGame = {"", 0, 0};
LegacyCommand g_acctCmdNuEntitleUser = {"", 0, 0};
LegacyCommand g_acctCmdGetLockerURL = {"", 0, 0};
LegacyCommand *g_acctCommandTable[] = {
    &g_acctCmdNuLogin,
    &g_acctCmdNuAddAccount,
    &g_acctCmdNuAddPersona,
    &g_acctCmdNuDisablePersona,
    &g_acctCmdGetCountryList,
    &g_acctCmdNuGetTos,
    &g_acctCmdNuCreateEncryptedToken,
    &g_acctCmdNuSuggestPersonas,
    &g_acctCmdNuLoginPersona,
    &g_acctCmdNuUpdatePassword,
    &g_acctCmdNuGetAccount,
    &g_acctCmdNuGetAccountByNuid,
    &g_acctCmdNuGetAccountByPS3Ticket,
    &g_acctCmdNuGetPersonas,
    &g_acctCmdNuUpdateAccount,
    &g_acctCmdGameSpyPreAuth,
    &g_acctCmdNuXBL360Login,
    &g_acctCmdNuXBL360AddAccount,
    &g_acctCmdNuPS3Login,
    &g_acctCmdNuPS3AddAccount,
    &g_acctCmdTransactionException,
    &g_acctCmdNuLookupUserInfo,
    &g_acctCmdNuSearchOwners,
    &g_acctCmdGetTelemetryToken,
    &g_acctCmdNuGetEntitlements,
    &g_acctCmdNuGetEntitlementCount,
    &g_acctCmdNuEntitleGame,
    &g_acctCmdNuEntitleUser,
    &g_acctCmdGetLockerURL,
    0,
};
} // namespace Fesl

// From src/ThirdParty_Fesl/0x004215A0_FUN_004215A0.cpp
// FUNCTION: 0x004215A0 eastl::VectorBase<int,eastl::fixed_vector_allocator<4,32,4,0,1,Fesl::ContainerAllocator> >::DoFree
template void FeslIntVectorBase::DoFree(int *, FeslIntVectorBase::size_type);
template void FeslTransactionVectorBase::DoFree(Fesl::PendingTransaction *, FeslTransactionVectorBase::size_type);

// FUNCTION: 0x0042A2D0 eastl::VectorBase<Fesl::PendingTransaction,eastl::fixed_vector_allocator<92,128,4,0,1,Fesl::ContainerAllocator> >::DoAllocate
template <> Fesl::PendingTransaction *FeslTransactionVectorBase::DoAllocate(FeslTransactionVectorBase::size_type count)
{
    if (count)
    {
        unsigned size = count * sizeof(Fesl::PendingTransaction);
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            return static_cast<Fesl::PendingTransaction *>(DAT_00C1D9E0->vf07_Allocate(size, 0));
        return static_cast<Fesl::PendingTransaction *>(malloc(size));
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x0042E7F0_FUN_0042E7F0.cpp
// FUNCTION: 0x0042E7F0 eastl::vector<Fesl::PendingTransaction,eastl::fixed_vector_allocator<92,128,4,0,1,Fesl::ContainerAllocator> >::DoDestroyValues
template <> void FeslTransactionVector::DoDestroyValues(Fesl::PendingTransaction *first, Fesl::PendingTransaction *last)
{
    for (; first < last; ++first)
    {
        Fesl::TransactionPayload *b = first->block;
        if (b)
        {
            b->~TransactionPayload();
            Fesl::TransactionPayload::operator delete(b);
        }
        first->state = 0;
        first->id = 0;
        first->response = 0;
        first->context = 0;
        first->timeout = 0;
        first->block = 0;
        first->payloadSize = 0;
        first->callback.Clear();
        first->statusCallback.Clear();
        first->debugError = 0;
    }
}

__forceinline Fesl::TagFieldReader::~TagFieldReader()
{
}
