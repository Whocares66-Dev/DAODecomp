#include <algorithm>
#include "Legacy/AddInRecordStandIns.h"  // verified class header (tools/adopt.py)

extern "C" void __cdecl _invalid_parameter_noinfo();
bool operator==(const AddInRecord& a, const AddInRecord& b);

class AddInRecordIterator : public std::_Iterator_base {
public:
    typedef std::random_access_iterator_tag iterator_category;
    typedef AddInRecord value_type;
    typedef int difference_type;
    typedef AddInRecord* pointer;
    typedef AddInRecord& reference;
    typedef std::_Range_checked_iterator_tag _Checked_iterator_category;
    typedef AddInRecord* _Checked_iterator_base_type;
    AddInRecord* ptr;
    AddInRecordIterator(AddInRecord* p, const std::vector<AddInRecord>* v) {
        if (!(v && reinterpret_cast<AddInRecord*>(v->pad[1]) <= p && p <= reinterpret_cast<AddInRecord*>(v->pad[2])))
            _invalid_parameter_noinfo();
        _Mycont = reinterpret_cast<const std::_Container_base*>(v);
        ptr = p;
    }
    AddInRecord* _Checked_iterator_base() const { return ptr; }
    void _Checked_iterator_assign_from_base(AddInRecord* p) { ptr = p; }
    bool operator!=(const AddInRecordIterator& other) const {
        if (!(_Mycont && _Mycont == other._Mycont)) _invalid_parameter_noinfo();
        return ptr != other.ptr;
    }
};

class AddInsManager {
public:
    std::vector<AddInRecord> records0;
    bool ContainsAddInRecord(const AddInRecord& record);
    AddInRecordIterator begin() { return AddInRecordIterator(reinterpret_cast<AddInRecord*>(records0.pad[1]), &records0); }
    AddInRecordIterator end() { return AddInRecordIterator(reinterpret_cast<AddInRecord*>(records0.pad[2]), &records0); }
};

// FUNCTION: 0x005F18A0
bool AddInsManager::ContainsAddInRecord(const AddInRecord& record)
{
    return std::find(begin(), end(), record) != end();
}

