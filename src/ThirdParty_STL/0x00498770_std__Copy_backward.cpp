#include <algorithm>
struct Offer { int data[0x174 / 4]; };
template<> Offer* __cdecl std::_Copy_backward_opt<Offer*, Offer*, std::forward_iterator_tag>(Offer*, Offer*, Offer*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
// FUNCTION: 0x00498770 std::_Copy_backward_opt
template Offer* __cdecl std::_Copy_backward_opt(Offer*, Offer*, Offer*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
