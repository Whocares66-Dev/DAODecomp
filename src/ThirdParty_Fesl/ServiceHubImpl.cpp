// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"

#include "Fesl/Allocator.h"
#include "Fesl/Debug.h"
#include "Fesl/FeslUnknown_0042A320.h"
#include "Fesl/TreeNode.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>

extern Fesl::Allocator *DAT_00C1D9E0;
extern Fesl::TitleParameters *DAT_00C1DA08;
extern Fesl::Debug *DAT_00C1D9E8;

// FUNCTION: 0x0041E250
ServiceHubImpl *FUN_0041E250()
{
    return DAT_00C1D9E4;
}

// FUNCTION: 0x004252C0
void *__stdcall FUN_004252C0(const ServiceHubImpl *hub, const Fesl::FeslUnknown_0041F960 *fields)
{
    switch (fields->GetMessageType())
    {
    case 0x61636869:
        return hub->services[1];
    case 0x61636374:
        return hub->services[0];
    case 0x6173736f:
        return hub->services[2];
    case 0x626c6f62:
        return hub->services[3];
    case 0x63686e6b:
        return hub->services[4];
    case 0x636c7562:
        return hub->services[5];
    case 0x6664626b:
        return hub->services[8];
    case 0x66696c74:
        return hub->services[15];
    case 0x66706c61:
        return hub->services[9];
    case 0x66737973:
        return hub->services[6];
    case 0x6773756d:
        return hub->services[10];
    case 0x706e6f77:
        return hub->services[13];
    case 0x70726573:
        return hub->services[14];
    case 0x72616e6b:
        return hub->services[16];
    case 0x72656370:
        return hub->services[17];
    case 0x786d7367:
        return hub->services[7];
    default:
        return 0;
    }
}

// FUNCTION: 0x0042F920
Fesl::TitleParameters *ServiceHubImpl::GetTitleParameters()
{
    return DAT_00C1DA08;
}

// FUNCTION: 0x0042F940
void *ServiceHubImpl::GetService2()
{
    return services[2];
}

// FUNCTION: 0x0042F960
void *ServiceHubImpl::GetService7()
{
    return services[7];
}

// FUNCTION: 0x0042F970
void *ServiceHubImpl::GetService9()
{
    return services[9];
}

// FUNCTION: 0x0042F9A0
void *ServiceHubImpl::GetService14()
{
    return services[14];
}

// FUNCTION: 0x0042F9B0
void *ServiceHubImpl::GetService17()
{
    return services[17];
}

// FUNCTION: 0x0042F9D0
void *ServiceHubImpl::GetManager1()
{
    return managers[1];
}

// FUNCTION: 0x0042F9E0
void *ServiceHubImpl::GetManager3()
{
    return managers[3];
}

// FUNCTION: 0x0042F9F0
void *ServiceHubImpl::GetManager4()
{
    return managers[4];
}

// FUNCTION: 0x0042FA00
void *ServiceHubImpl::GetManager5()
{
    return managers[5];
}

// FUNCTION: 0x0042FA10
void *ServiceHubImpl::GetManager8()
{
    return managers[8];
}

// FUNCTION: 0x00430B10
ServiceHubImpl *FUN_00430B10()
{
    if (!DAT_00C1D9E4)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        void *memory;
        if (DAT_00C1D9E0)
            memory = DAT_00C1D9E0->vf07_Allocate(sizeof(ServiceHubImpl), 0);
        else
            memory = malloc(sizeof(ServiceHubImpl));
        if (memory)
            DAT_00C1D9E4 = new (memory) ServiceHubImpl;
        else
            DAT_00C1D9E4 = 0;
    }
    return DAT_00C1D9E4;
}

__forceinline Fesl::FeslUnknown_0041D1B0::~FeslUnknown_0041D1B0()
{
}

// Reports services and managers that were not cleaned up; the members' destructors free the registration tree and
// the vector's overflow storage.
// FUNCTION: 0x0042FFB0 ServiceHubImpl::`scalar deleting destructor'
// FUNCTION: 0x0041CB50 Fesl::FeslUnknown_0041CB50::`scalar deleting destructor'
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

// Collect the matching keys before erasing their registrations from the tree.
// FUNCTION: 0x00430B70
void ServiceHubImpl::RemoveRegistrations(int value)
{
    Fesl::FeslUnknown_0042A320 keys;
    for (Registrations::iterator it = registrations.begin(); it != registrations.end(); ++it)
    {
        if (it->second.target->value == value)
            keys.Append(it->first);
    }
    for (int *key = keys.Begin(); key != keys.End(); ++key)
        registrations.erase(*key);
}

// FUNCTION: 0x0042FA20
void *ServiceHubImpl::GetManager6()
{
    return managers[6];
}

// FUNCTION: 0x005CF910
Fesl::FeslUnknown_00427090 *ServiceHubImpl::GetService6()
{
    return static_cast<Fesl::FeslUnknown_00427090 *>(services[6]);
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
