#include <algorithm>
struct OnlineRec24 { int d[9]; };
namespace std {
template<> OnlineRec24* _Copy_opt<OnlineRec24*, OnlineRec24*, forward_iterator_tag>(OnlineRec24*, OnlineRec24*, OnlineRec24*, forward_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);
}
typedef OnlineRec24* (*CopyFn)(OnlineRec24*, OnlineRec24*, OnlineRec24*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
// FUNCTION: 0x00479B30 std::_Copy_opt<OnlineRec24*,OnlineRec24*>
CopyFn g = &std::_Copy_opt<OnlineRec24*,OnlineRec24*>;
