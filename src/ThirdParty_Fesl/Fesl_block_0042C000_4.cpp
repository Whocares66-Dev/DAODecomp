// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "DirtySDK/NetConn.h"
#include "Fesl/Allocator.h"
#include "Fesl/FeslUnknown_0041CBB0.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_00426A80.h"
#include "Fesl/FeslUnknown_004278D0.h"
#include "Fesl/FeslUnknown_00431810.h"
#include "Fesl/TitleParameters.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"

extern const char *DAT_00BF1964;

extern bool DAT_00C1D9FE;
extern Fesl::TitleParameters *DAT_00C1DA08;
extern Fesl::FeslUnknown_00431810 *DAT_00C1DA20;
// Runs the service hub and network idle processing.

extern Fesl::Allocator *DAT_00C1D9E0;
typedef TransactorImpl::Transactions::base_type TransactionVector;
typedef eastl::VectorBase<Fesl::FeslUnknown_00422640, TransactorImpl::Transactions::fixed_allocator_type>
    TransactionVectorBase;
typedef eastl::generic_iterator<Fesl::FeslUnknown_00422640 *, void> TransactionIterator;

// The vector's helpers stay out of line: DoDestroyValues 0x0042E7F0, DoAllocate 0x0042A2D0, DoFree 0x004215A0
// (folded with the int vector's) and the uninitialized copy 0x00425BC0.
template <> void TransactionVector::DoDestroyValues(value_type *first, value_type *last);
template <> Fesl::FeslUnknown_00422640 *TransactionVectorBase::DoAllocate(size_type n);
template <> void TransactionVectorBase::DoFree(Fesl::FeslUnknown_00422640 *p, size_type n);
template <>
TransactionIterator eastl::uninitialized_copy_impl<TransactionIterator, TransactionIterator>(TransactionIterator,
                                                                                             TransactionIterator,
                                                                                             TransactionIterator,
                                                                                             eastl::false_type);

// The deferred-call vector's allocator copy is inline here.
__forceinline Fesl::FeslUnknown_0041CE70::FeslUnknown_0041CE70(const FeslUnknown_0041CE70 &other)
{
}

// The registration map's node pool constructors are out of line (0x004258F0, 0x00421500).
typedef ServiceHubImpl::Registrations::fixed_allocator_type RegistrationPool;
template <> RegistrationPool::fixed_node_pool(void *pNodeBuffer);
template <> RegistrationPool::fixed_node_pool(const RegistrationPool &x);

// From src/ThirdParty_Fesl/0x0042C7B0_FUN_0042C7B0.cpp
// FUNCTION: 0x0042C7B0
void Fesl::FeslUnknown_004278D0::FUN_0042C7B0(FeslUnknown_0041F960 *fields, const char *sessionId, const Event *events,
                                              const Attributes *attributes, unsigned count)
{
    int storage[16], valueStorage[8], attrStorage[8];
    char *buf = (char *)storage;
    char *value = (char *)valueStorage;
    char *attr = (char *)attrStorage;
    const char *txn = DAT_00BF1964;
    fields->FUN_0041FE20();
    fields->SetMessageType(0x6773756d);
    fields->FUN_00424690("TXN", txn);
    fields->FUN_00424690("sessionId", sessionId);
    fields->FUN_00424580("events.[]", count);
    unsigned i = 0;
    if (i < count)
    {
        const Event *event = events;
        do
        {
            sprintf(buf, "events.%d.userId", i);
            sprintf(value, "%I64d", event->userId);
            fields->FUN_00424690(buf, value);
            sprintf(buf, "events.%d.eventType", i);
            fields->FUN_00424690(buf, event->type);
            sprintf(buf, "events.%d.eventTime", i);
            fields->FUN_00424580(buf, event->time);
            sprintf(attr, "events.%d.attributes", i);
            FUN_00427C70(fields, attr, attributes[i].fields, attributes[i].count, 0, 0);
            ++i;
            ++event;
        } while (i < count);
    }
}

// From src/ThirdParty_Fesl/0x0042EBD0_FUN_0042EBD0.cpp
// FUNCTION: 0x0042EBD0
void FUN_0042EBD0()
{
    ServiceHubImpl *hub = DAT_00C1D9E4;
    DAT_00C1D9FE = true;
    if (DAT_00C1DA20)
        DAT_00C1DA20->FUN_004323C0();
    else
    {
        if (!hub)
        {
            DAT_00C1D9FE = false;
            return;
        }
        if (!(static_cast<const Fesl::FeslUnknown_0041CBB0 *>(DAT_00C1DA08->GetFrameworkParameters())->GetOptions() &
              2))
            DirtySDK::NetConnIdle();
    }
    if (hub)
        hub->Idle();
    DAT_00C1D9FE = false;
}

// Destroys the transactions and frees the storage unless it is the inline buffer.
// From src/ThirdParty_Fesl/0x0042ED10_FUN_0042ED10.cpp
// FUNCTION: 0x0042ED10 eastl::vector<Fesl::FeslUnknown_00422640, eastl::fixed_vector_allocator<92,128,4,0,1,Fesl::FeslUnknown_0041CE70> >::~vector
template TransactionVector::~vector();

// Inserts a transaction record, growing the array when it is full.
// From src/ThirdParty_Fesl/0x0042EE30_FUN_0042EE30.cpp
// FUNCTION: 0x0042EE30 eastl::vector<Fesl::FeslUnknown_00422640, eastl::fixed_vector_allocator<92,128,4,0,1,Fesl::FeslUnknown_0041CE70> >::DoInsertValue
template void TransactionVector::DoInsertValue(iterator position, const value_type &value);

// Appends a cleared transaction record.
// From src/ThirdParty_Fesl/0x0042F740_FUN_0042F740.cpp
// FUNCTION: 0x0042F740 eastl::vector<Fesl::FeslUnknown_00422640, eastl::fixed_vector_allocator<92,128,4,0,1,Fesl::FeslUnknown_0041CE70> >::push_back
template void TransactionVector::push_back();

// From src/ThirdParty_Fesl/0x0042F420_FUN_0042F420.cpp
// The packet's field list is destroyed inline here.
__forceinline Fesl::FeslUnknown_0041D1B0::~FeslUnknown_0041D1B0()
{
}

// Logs and sends one request through the transport, then frees the packet's payload.
// FUNCTION: 0x0042F420
int FUN_0042F420(Fesl::FeslUnknown_0041F960 *request, const char *direction, Fesl::FeslUnknown_00426A80 *transport)
{
    Fesl::FeslAriesPacket packet;
    unsigned char allocated = Fesl::FUN_004208C0(&packet, request);
    FUN_0042F070(&packet, direction);
    int result = transport->Send(&packet);
    if (allocated)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(const_cast<char *>(packet.payload), 2);
    }
    return result;
}

// From src/ThirdParty_Fesl/0x0042FE80_FUN_0042FE80.cpp
// FUNCTION: 0x0042FE80
ServiceHubImpl::ServiceHubImpl()
{
    memset(listeners, 0, sizeof(listeners));
    memset(services, 0, sizeof(services));
    memset(managers, 0, sizeof(managers));
    macAddress[0] = 0;
    unkE0 = 0;
    unkF4 = 0;
    unkDC = 0;
    unkF0 = 0;
    unk04 = 0;
    unk68 = 0;
    unk760 = 0;
}

const char *DAT_00BF1964;
bool DAT_00C1D9FE;
