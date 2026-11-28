#include "SmartData/MemberIterator.h"

namespace SmartData
{
class SmartObject
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual MemberIteratorNode *Slot17();
};
} // namespace SmartData

namespace SmartData
{
extern int g_nullAttribute;
}

extern int g_emptyString;

// From src/Data/0x005C7D60_SmartData_MemberIterator_MemberIterator.cpp
// FUNCTION: 0x005C7D60
SmartData::MemberIterator::MemberIterator(void *owner)
{
    this->owner = owner;
    unk8 = owner ? ((SmartData::SmartObject *)owner)->Slot17() : 0;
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
    if (this->unk8 != 0)
        return this->unk8->unk0C();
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
