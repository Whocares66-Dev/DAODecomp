// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include <EASTL/fixed_vector.h>
#include "Fesl/ContainerAllocator.h"
#include "Fesl/TagFieldReader.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/AchievementGroupDefinition.h"
#include "Fesl/NextChunkReader.h"
#include "Fesl/PendingTransaction.h"
#include "DirtySDK/TagField.h"

typedef eastl::VectorBase<
    int, eastl::fixed_vector_allocator<sizeof(int), 32, sizeof(int), 0, true, Fesl::ContainerAllocator> >
    FeslIntVectorBase;
typedef eastl::fixed_vector<Fesl::PendingTransaction, 128, true, Fesl::ContainerAllocator>::base_type
    FeslTransactionVector;
typedef eastl::VectorBase<
    Fesl::PendingTransaction,
    eastl::fixed_vector_allocator<sizeof(Fesl::PendingTransaction), 128, 4, 0, true, Fesl::ContainerAllocator> >
    FeslTransactionVectorBase;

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

static __forceinline bool ReadGroupString(Fesl::TxnPacket *owner, const char *key, char *out)
{
    unsigned char *field = owner->Find(key);
    if (field)
    {
        DirtySDK::TagFieldGetString(field, reinterpret_cast<unsigned char *>(out), 32, (unsigned char *)"");
        return true;
    }
    out[0] = 0;
    return false;
}
