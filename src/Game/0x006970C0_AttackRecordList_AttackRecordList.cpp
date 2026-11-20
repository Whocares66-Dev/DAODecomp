// Candidate for 0x006970C0 AttackRecordList::AttackRecordList.

#include <string.h>

template <class T>
class FixedArray {
public:
    FixedArray(unsigned int count);
    ~FixedArray();
    void Resize(unsigned int count);
    T* data;
    unsigned int count;
};

class CastRecord;

class AttackRecordList {
public:
    AttackRecordList();
    FixedArray<unsigned int> hands;
    CastRecord* castRecord;
};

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
