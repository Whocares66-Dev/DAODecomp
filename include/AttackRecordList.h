#pragma once
// Some includers still rename the record types around this header.
#pragma push_macro("AttackRecord")
#pragma push_macro("CastRecord")
#undef AttackRecord
#undef CastRecord

// AttackRecordList::Get uses the recovered name for the first word.
#define unk0 result
#include "AttackRecord.h"
#undef unk0
#include "CastRecord.h"
#include <string.h>

namespace Core { class PointerArray { public: void Free() throw(); }; }
template <class T> class FixedArray {
public:
    FixedArray(unsigned int count);
    ~FixedArray() { reinterpret_cast<Core::PointerArray*>(this)->Free(); }
    void Resize(unsigned int count);
    T* data;
    unsigned int count;
};

class AttackRecordList {
public:
    AttackRecordList();
    ~AttackRecordList();
    AttackRecord* Get(unsigned int index);
    FixedArray<unsigned int> hands;
    CastRecord* castRecord;
};

#pragma pop_macro("CastRecord")
#pragma pop_macro("AttackRecord")
