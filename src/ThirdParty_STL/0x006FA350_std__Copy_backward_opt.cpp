#include <algorithm>
class CResRef {
    char data[68];
public:
    void* CopyLowered(void*, void*);
    CResRef& operator=(const CResRef& rhs) { struct Temp { int words[17]; } temp; CopyLowered((char*)&temp + 3, (void*)&rhs); return *this; }
};
class CSAreaList { public: struct Entry { unsigned id; CResRef res; }; };
// FUNCTION: 0x006FA350 std::_Copy_backward_opt<CSAreaList::Entry*,CSAreaList::Entry*>
template CSAreaList::Entry* std::_Copy_backward_opt(CSAreaList::Entry*, CSAreaList::Entry*, CSAreaList::Entry*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
