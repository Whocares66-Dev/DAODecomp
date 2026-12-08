#include "PCH/DataPCH.h"
#include "SmartData/MemberIterator.h"
#include "ECBase/ECString.h"
#include "SmartData/IAttribute.h"
#include "SmartData/NullAttribute.h"

namespace SmartData
{
extern NullAttribute g_nullAttribute;
} // namespace SmartData

extern ECBase::ECString g_emptyString;

// FUNCTION: 0x005C7D60
SmartData::MemberIterator::MemberIterator(void *owner)
{
    this->owner = owner;
    current = owner ? (MemberIteratorNode *)((SmartData::IAttribute *)owner)->CreateMemberIterator() : 0;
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
        current->Advance();
    }
}

// FUNCTION: 0x005C7DD0
bool SmartData::MemberIterator::IsValid()
{
    if (current != 0)
        return current->Slot2();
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
        IAttribute *v = static_cast<IAttribute *>(current->GetValue());
        if (v != 0)
        {
            return v;
        }
    }
    return &g_nullAttribute;
}

// FUNCTION: 0x005C7E50
ECBase::ECString *SmartData::MemberIterator::GetName()
{
    if (owner != 0)
    {
        return static_cast<ECBase::ECString *>(static_cast<MemberIteratorNode *>(owner)->GetNameForKey(GetKey()));
    }
    return &g_emptyString;
}
