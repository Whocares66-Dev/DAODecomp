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
    unk8 = owner ? (MemberIteratorNode *)((SmartData::IAttribute *)owner)->CreateMemberIterator() : 0;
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
    if (target != 0)
        return target->Slot2();
    return false;
}

// From src/Data/0x005C7DF0_SmartData_MemberIterator_GetKey.cpp
// FUNCTION: 0x005C7DF0
unsigned int SmartData::MemberIterator::GetKey()
{
    if (current != 0)
        return current->unk0C();
    return 0;
}

// From src/Data/0x005C7E10_SmartData_MemberIterator_GetValue.cpp
// FUNCTION: 0x005C7E10
void *SmartData::MemberIterator::GetValue()
{
    if (unk8 != 0)
    {
        void *v = unk8->GetValue();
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
    if (unk4 != 0)
    {
        return unk4->GetNameForKey(GetKey());
    }
    return &g_emptyString;
}
