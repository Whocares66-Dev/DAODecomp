#include <algorithm>
namespace FilteredGroupedItemView { struct Entry { int d[34]; Entry& operator=(const Entry&); }; }
namespace std {
template<class In, class Out> Out* _Copy_opt(In* first, In* last, Out* dest, random_access_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);
template<class In, class Out> Out* _Copy_impl(In* first, In* last, Out* dest, random_access_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag) {
    _Copy_opt(first, last, dest, random_access_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return dest + (last - first);
}
}
// FUNCTION: 0x007F8EF0 std::_Copy_impl<FilteredGroupedItemView::Entry*,FilteredGroupedItemView::Entry*>
template FilteredGroupedItemView::Entry* std::_Copy_impl(FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
