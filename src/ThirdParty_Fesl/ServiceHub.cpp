// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/FeslUnknown_0042A320.h"
#include "Fesl/TreeNode.h"
#include "Fesl/TxnPacket.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>

extern Fesl::AllocatorImpl *DAT_00C1D9E0;

extern Fesl::TitleParametersImpl *DAT_00C1DA08;

extern Fesl::Debug *DAT_00C1D9E8;

// Reports services and managers that were not cleaned up; the members' destructors free the registration tree and
// the vector's overflow storage.
// FUNCTION: 0x0042FFB0 ServiceHubImpl::`scalar deleting destructor'
// FUNCTION: 0x0041CB50 Fesl::ServiceHub::`scalar deleting destructor'
// FUNCTION: 0x0042F830
ServiceHubImpl::~ServiceHubImpl() throw()
{
    for (int i = 0; i < 19; ++i)
        if (services[i])
            DAT_00C1D9E8->Printf(0x100, "Error: Service #%i not cleaned up properly!!\n", i);
    for (int j = 0; j < 9; ++j)
        if (managers[j])
            DAT_00C1D9E8->Printf(0x100, "Error: Manager #%i not cleaned up properly!!\n", j);
}

typedef ServiceHubImpl::Registrations RegistrationMap;

typedef RegistrationMap::iterator RegistrationIterator;

template __forceinline RegistrationIterator::rbtree_iterator(const node_type *pNode);

template __forceinline RegistrationIterator::rbtree_iterator(const iterator &x);

template __forceinline RegistrationIterator &RegistrationIterator::operator++();

template __forceinline RegistrationIterator::pointer RegistrationIterator::operator->() const;

typedef RegistrationMap::base_type::base_type RegistrationTree;

template __forceinline RegistrationIterator RegistrationTree::find(const int &);
