#include "PCH/DataPCH.h"
#include "SmartData/MemberIterator.h"
#include "ECBase/ECString.h"
#include "SmartData/IAttribute.h"
#include "SmartData/NullAttribute.h"

extern ECBase::ECString g_emptyString;

// FUNCTION: 0x005C7D60
SmartData::MemberIterator::MemberIterator(IAttribute *owner)
{
    this->owner = owner;
    current = owner ? static_cast<MemberIteratorImpl *>(owner->CreateMemberIterator()) : 0;
}

// FUNCTION: 0x005C7D90
SmartData::MemberIterator::~MemberIterator()
{
    delete current;
}

// FUNCTION: 0x005C7DB0
void SmartData::MemberIterator::MoveNext()
{
    if (current != 0)
    {
        current->MoveNext();
    }
}

// FUNCTION: 0x005C7DD0
bool SmartData::MemberIterator::IsValid()
{
    if (current != 0)
        return current->IsValid();
    return false;
}

// FUNCTION: 0x005C7DF0
unsigned int SmartData::MemberIterator::GetKey()
{
    if (current != 0)
        return current->GetKey();
    return 0;
}

// FUNCTION: 0x005C7E10
SmartData::IAttribute *SmartData::MemberIterator::GetValue()
{
    if (current != 0)
    {
        IAttribute *v = current->GetValue();
        if (v != 0)
        {
            return v;
        }
    }
    return &g_nullAttribute;
}

// FUNCTION: 0x005C7E30 SmartData::MemberIterator::`scalar deleting destructor'

// FUNCTION: 0x005C7E50
ECBase::ECString *SmartData::MemberIterator::GetName()
{
    if (owner != 0)
    {
        return owner->GetMemberName(GetKey());
    }
    return &g_emptyString;
}
