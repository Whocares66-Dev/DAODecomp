#include "AttackRecordList.h"
#include "CastRecord.h"

class CastRecordHolder
{
  public:
    int pad0[2];
    CastRecord *unk8;
    CastRecord *Get();
};

// From src/Game/0x006970C0_AttackRecordList_AttackRecordList.cpp
// FUNCTION: 0x006970C0
AttackRecordList::AttackRecordList() : hands(0)
{
    hands.Resize(2);
    unsigned int i;
    memset(&i, 0, sizeof(i));
    if (i < hands.count)
    {
        do
        {
            AttackRecord **q = hands.Data() + i;
            ++i;
            *q = 0;
        } while (i < hands.count);
    }
    castRecord = 0;
}

// From src/Game/0x00697150_AttackRecordList_AttackRecordList.cpp
// FUNCTION: 0x00697150
AttackRecordList::~AttackRecordList()
{
    for (unsigned i = 0; i < hands.count; ++i)
    {
        AttackRecord **slot = hands.At(i);
        if (*slot)
        {
            slot = hands.At(i);
            ::operator delete(*slot);
            slot = hands.At(i);
            *slot = 0;
        }
    }
    if (castRecord)
    {
        delete castRecord;
        castRecord = 0;
    }
}

// From src/Game/0x00697220_AttackRecordList_Get.cpp
// FUNCTION: 0x00697220
AttackRecord *AttackRecordList::Get(unsigned int index)
{
    if (!(index < 2))
        return 0;
    AttackRecord **slot;
    slot = hands.At(index);
    if (*slot == 0)
    {
        AttackRecord *r = (AttackRecord *)::operator new(12);
        if (r != 0)
        {
            r->result = 0;
            r->targetId = -1;
            r->effectId = -1;
        }
        else
        {
            r = 0;
        }
        slot = hands.At(index);
        *slot = r;
    }
    slot = hands.At(index);
    return *slot;
}

// FUNCTION: 0x006972A0
CastRecord *CastRecordHolder::Get()
{
    if (unk8 == 0)
    {
        unk8 = new CastRecord();
    }
    return unk8;
}
