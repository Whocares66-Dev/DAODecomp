#include "Legacy/AddInRecordStandIns.h"

namespace std {
    template<class I, class T> I _Find(I first, I last, const T& value);
}
extern "C" void __cdecl _invalid_parameter_noinfo();

// Checked iterators retain the vector owner along with the element pointer.
class RecordIterator {
public:
    const std::vector<AddInRecord>* owner;
    AddInRecord* ptr;
    RecordIterator(AddInRecord* p, const std::vector<AddInRecord>* v) {
        if (!(v != 0 && (AddInRecord*)v->pad[1] <= p && p <= (AddInRecord*)v->pad[2]))
            _invalid_parameter_noinfo();
        owner = v;
        ptr = p;
    }
    bool operator==(const RecordIterator& other) const {
        if (!(owner != 0 && owner == other.owner)) _invalid_parameter_noinfo();
        return ptr == other.ptr;
    }
    int operator-(const RecordIterator& other) const {
        if (!(owner != 0 && owner == other.owner)) _invalid_parameter_noinfo();
        return ptr - other.ptr;
    }
};
__forceinline RecordIterator FindRecord(RecordIterator first, RecordIterator last, const AddInRecord& value) {
    first.ptr = std::_Find(first.ptr, last.ptr, value);
    return first;
}
class AddInsManager {
public:
    std::vector<AddInRecord> records0;
    RecordIterator begin() { return RecordIterator((AddInRecord*)records0.pad[1], &records0); }
    RecordIterator end() { return RecordIterator((AddInRecord*)records0.pad[2], &records0); }
    int IndexOfAddInRecord(const AddInRecord& record);
};

// FUNCTION: 0x005F1910
int AddInsManager::IndexOfAddInRecord(const AddInRecord& record)
{
    RecordIterator it = FindRecord(begin(), end(), record);
    if (it == end()) {
        return -1;
    }
    return (int)(it - begin());
}
