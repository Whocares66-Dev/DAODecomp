#include <algorithm>
struct TintBlock { int data[47]; };
template<> TintBlock* __cdecl std::_Copy_backward_opt<TintBlock*, TintBlock*, std::forward_iterator_tag>(TintBlock*, TintBlock*, TintBlock*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
// FUNCTION: 0x006A4E40 std::_Copy_backward_opt<TintBlock*>
template TintBlock* __cdecl std::_Copy_backward_opt(TintBlock*, TintBlock*, TintBlock*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
