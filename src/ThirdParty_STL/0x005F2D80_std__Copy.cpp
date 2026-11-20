#include <algorithm>

struct AddInXmlEntry { int data[177]; };

namespace std {
template<class In, class Out>
Out* _Copy_opt(In* first, In* last, Out* dest, random_access_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);

template<class In, class Out>
Out* _Copy(In* first, In* last, Out* dest) {
    _Copy_opt(first, last, dest, random_access_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return dest + (last - first);
}
}

// FUNCTION: 0x005F2D80 std::_Copy<AddInXmlEntry*>
template AddInXmlEntry* std::_Copy(AddInXmlEntry*, AddInXmlEntry*, AddInXmlEntry*);
