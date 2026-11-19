// Candidate for 0x00697220 AttackRecordList::Get.

void* operator_new(unsigned int size);

struct AttackRecord {
    int result;
    int targetId;
    int effectId;
};

namespace ECBase {
template<class T> struct ECStaticArray {
    static T s_default;
};
template<class T> T ECStaticArray<T>::s_default;
}

class AttackRecordList {
public:
    AttackRecord** data;
    unsigned int count;
    AttackRecord* Get(unsigned int index);
};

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
