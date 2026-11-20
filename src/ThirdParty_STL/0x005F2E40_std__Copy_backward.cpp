#include <algorithm>

struct AddInXmlEntry { int data[177]; };

template<> AddInXmlEntry* __cdecl std::_Copy_backward_opt<AddInXmlEntry*, AddInXmlEntry*, std::forward_iterator_tag>(AddInXmlEntry*, AddInXmlEntry*, AddInXmlEntry*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

namespace std {
template<class T> T* _Copy_backward(T* first, T* last, T* destEnd) {
    int local4 = 0;
    int local8 = 0;
    _Copy_backward_opt(first, last, destEnd, forward_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return destEnd - (last - first);
}
}

// FUNCTION: 0x005F2E40 std::_Copy_backward<AddInXmlEntry*>
template AddInXmlEntry* std::_Copy_backward(AddInXmlEntry*, AddInXmlEntry*, AddInXmlEntry*);
