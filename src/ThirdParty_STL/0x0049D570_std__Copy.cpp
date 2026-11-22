#include "AddInItem.h"

namespace std {
struct input_iterator_tag {};
struct forward_iterator_tag : input_iterator_tag {};
struct bidirectional_iterator_tag : forward_iterator_tag {};
struct random_access_iterator_tag : bidirectional_iterator_tag {};
struct _Nonscalar_ptr_iterator_tag {};
struct _Range_checked_iterator_tag {};

template<class I, class O, class C>
O _Copy_opt(I first, I last, O dest, C, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);

template<class I, class O> inline O _Copy(I first, I last, O dest) {
    _Copy_opt(first, last, dest, random_access_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return dest + (last - first);
}
}
// FUNCTION: 0x0049D570 std::_Copy<AddInItem*,AddInItem*>
template AddInItem* std::_Copy<AddInItem*,AddInItem*>(AddInItem*,AddInItem*,AddInItem*);
