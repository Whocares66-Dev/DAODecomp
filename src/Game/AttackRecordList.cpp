#include "../../include/AttackRecordList.h"

void operator_delete(void*);

namespace ECBase {
template<class T> struct ECStaticArray { static T s_default; };
}

namespace ECBase {
template<class T> T ECStaticArray<T>::s_default;
}



void* operator_new(unsigned int size);

// From src/Game/0x006970C0_AttackRecordList_AttackRecordList.cpp
// FUNCTION: 0x006970C0
AttackRecordList::AttackRecordList()
    : hands(0)
{
    hands.Resize(2);
    unsigned int i;
    memset(&i, 0, sizeof(i));
    if (i < hands.count) {
        do {
            unsigned int* q = hands.data + i;
            ++i;
            *q = 0;
        } while (i < hands.count);
    }
    castRecord = 0;
}

#define count hands.count
#define data reinterpret_cast<AttackRecord**>(hands.data)
// From src/Game/0x00697150_AttackRecordList_AttackRecordList.cpp
// FUNCTION: 0x00697150
AttackRecordList::~AttackRecordList() {
    for (unsigned i = 0; i < count; ++i) {
        AttackRecord** slot = i >= count ? &ECBase::ECStaticArray<AttackRecord*>::s_default : &data[i];
        if (*slot) {
            slot = i >= count ? &ECBase::ECStaticArray<AttackRecord*>::s_default : &data[i];
            operator_delete(*slot);
            slot = i >= count ? &ECBase::ECStaticArray<AttackRecord*>::s_default : &data[i];
            *slot = 0;
        }
    }
    if (castRecord) { delete castRecord; castRecord = 0; }
}

// From src/Game/0x00697220_AttackRecordList_Get.cpp
// FUNCTION: 0x00697220
AttackRecord* AttackRecordList::Get(unsigned int index)
{
    if (!(index < 2))
        return 0;
    AttackRecord** slot;
    if (index >= count)
        slot = &ECBase::ECStaticArray<AttackRecord*>::s_default;
    else
        slot = &data[index];
    if (*slot == 0) {
        AttackRecord* r = (AttackRecord*)operator_new(12);
        if (r != 0) {
            r->result = 0;
            r->targetId = -1;
            r->effectId = -1;
        } else {
            r = 0;
        }
        if (index >= count)
            slot = &ECBase::ECStaticArray<AttackRecord*>::s_default;
        else
            slot = &data[index];
        *slot = r;
    }
    if (index >= count)
        slot = &ECBase::ECStaticArray<AttackRecord*>::s_default;
    else
        slot = &data[index];
    return *slot;
}

