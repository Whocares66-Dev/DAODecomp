// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/Debug.h"
#include "DirtySDK/NetConn.h"
#include "DirtySDK/SocketLookup.h"
#include "Fesl/FrameworkParameters.h"
#include "Fesl/TitleParametersImpl.h"
#include "ServiceHubImpl.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/FeslUnknown_0042A320.h"
#include "Fesl/TreeNode.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/SystemService.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TransactorImpl.h"
#include "Fesl/PendingTransaction.h"
#include "Fesl/AriesConnection.h"
#include "Fesl/HostResolverImpl.h"
#include "Fesl/TxnService.h"
#include "Fesl/FeslTransactionTransport.h"
#include "Fesl/TheaterTransactionTransport.h"
// The SDK's winnt.h and VC8's intrin.h (through the listener lists) declare these two differently.
#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#include <intrin.h>
#include "Fesl/UserManagerImpl.h"
#include "Fesl/CoreServicesRegistration.h"
#include "Fesl/TagFieldReader.h"
#include "Fesl/RankingService.h"
#include "Fesl/TheaterService.h"
#include "Fesl/ConnectionStateNotifier.h"
#include "Fesl/MemberCallback.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/SessionSettings.h"
#include "Fesl/ConnectionSession.h"
#include "Fesl/ServerInfoImpl.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset

ServiceHubImpl *DAT_00C1D9E4 = 0;

bool DAT_00C1D9FE;

typedef ServiceHubImpl::Registrations::fixed_allocator_type RegistrationPool;

template <> RegistrationPool::fixed_node_pool(void *pNodeBuffer);

template <> RegistrationPool::fixed_node_pool(const RegistrationPool &x);

__forceinline Fesl::ContainerAllocator::ContainerAllocator(const ContainerAllocator &other)
{
}

extern Fesl::TheaterTransactionTransport DAT_00BF1DE0;

Fesl::AriesConnection *FUN_00426D60(int size); // 0x00426D60

Fesl::TheaterService *FUN_004297C0(ServiceHubImpl *hub); // 0x004297C0

#pragma pointers_to_members(full_generality, multiple_inheritance)

typedef void (ServiceHubImpl::*TheaterLookupCallback)(int, void *);

static __forceinline void MakeTheaterLookupCallbacks(Fesl::HostResolver::Callbacks &callbacks, ServiceHubImpl *receiver,
                                                     const void *member, unsigned size)
{
    callbacks.payload.context = receiver;
    callbacks.callback = reinterpret_cast<Fesl::HostResolver::Callback>(&Fesl::FUN_00431FA0);
    memcpy(callbacks.payload.bytes, member, size);
}

typedef ServiceHubImpl::Registrations RegistrationMap;

typedef RegistrationMap::iterator RegistrationIterator;

template __forceinline RegistrationIterator::rbtree_iterator(const node_type *pNode);

template __forceinline RegistrationIterator::rbtree_iterator(const iterator &x);

template __forceinline RegistrationIterator &RegistrationIterator::operator++();

template __forceinline RegistrationIterator::pointer RegistrationIterator::operator->() const;

typedef RegistrationMap::base_type::base_type RegistrationTree;

template __forceinline RegistrationIterator RegistrationTree::find(const int &);

// FUNCTION: 0x005CF910
Fesl::SystemService *ServiceHubImpl::GetService6()
{
    return static_cast<Fesl::SystemService *>(services[6]);
}

// FUNCTION: 0x00844F90
void *ServiceHubImpl::GetService16()
{
    return services[16];
}

// FUNCTION: 0x00844FA0
void *ServiceHubImpl::GetService13()
{
    return services[13];
}

// FUNCTION: 0x00866CA0
void *ServiceHubImpl::GetService8()
{
    return services[8];
}

// FUNCTION: 0x0086E100
void *ServiceHubImpl::GetService10()
{
    return services[10];
}

// Folded service/manager getters on ServiceHubImpl (vftable 0x00AE4968).
void *ServiceHubImpl::GetService1()
{
    return services[1];
}

void *ServiceHubImpl::GetService3()
{
    return services[5];
}

void *ServiceHubImpl::GetService4()
{
    return services[4];
}

void *ServiceHubImpl::GetService5()
{
    return services[3];
}

void *ServiceHubImpl::GetService11()
{
    return services[11];
}

void *ServiceHubImpl::GetService12()
{
    return services[12];
}

void *ServiceHubImpl::GetService15()
{
    return services[18];
}

void *ServiceHubImpl::GetService18()
{
    return services[15];
}

void *ServiceHubImpl::GetManager0()
{
    return managers[0];
}

void *ServiceHubImpl::GetManager2()
{
    return managers[2];
}

void *ServiceHubImpl::GetManager7()
{
    return managers[7];
}
