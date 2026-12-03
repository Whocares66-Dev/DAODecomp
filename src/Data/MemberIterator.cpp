#include "SmartData/MemberIterator.h"
#include "SmartData/IAttribute.h"

namespace SmartData
{
class NullAttribute;
extern NullAttribute g_nullAttribute;
} // namespace SmartData

extern ECBase::ECString g_emptyString;

// From src/Data/0x005C7D60_SmartData_MemberIterator_MemberIterator.cpp
// FUNCTION: 0x005C7D60
SmartData::MemberIterator::MemberIterator(void *owner)
{
    this->owner = owner;
    current = owner ? (MemberIteratorNode *)((SmartData::IAttribute *)owner)->CreateMemberIterator() : 0;
}

// From src/Data/0x005C7D90_SmartData_MemberIterator_MemberIterator.cpp
// FUNCTION: 0x005C7D90
SmartData::MemberIterator::~MemberIterator()
{
    delete current;
}

// From src/Data/0x005C7DB0_SmartData_MemberIterator_MoveNext.cpp
// FUNCTION: 0x005C7DB0
void SmartData::MemberIterator::MoveNext()
{
    if (current != 0)
    {
        current->Advance();
    }
}

// From src/Data/0x005C7DD0_SmartData_MemberIterator_IsValid.cpp
// FUNCTION: 0x005C7DD0
bool SmartData::MemberIterator::IsValid()
{
    if (current != 0)
        return current->Slot2();
    return false;
}

// From src/Data/0x005C7DF0_SmartData_MemberIterator_GetKey.cpp
// FUNCTION: 0x005C7DF0
unsigned int SmartData::MemberIterator::GetKey()
{
    if (current != 0)
        return current->GetKey();
    return 0;
}

// From src/Data/0x005C7E10_SmartData_MemberIterator_GetValue.cpp
// FUNCTION: 0x005C7E10
void *SmartData::MemberIterator::GetValue()
{
    if (current != 0)
    {
        void *v = current->GetValue();
        if (v != 0)
        {
            return v;
        }
    }
    return &g_nullAttribute;
}

// From src/Data/0x005C7E50_SmartData_MemberIterator_GetName.cpp
// FUNCTION: 0x005C7E50
void *SmartData::MemberIterator::GetName()
{
    if (owner != 0)
    {
        return static_cast<MemberIteratorNode *>(owner)->GetNameForKey(GetKey());
    }
    return &g_emptyString;
}
