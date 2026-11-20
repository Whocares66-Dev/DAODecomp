#include <algorithm>
struct Elem12 { int d[3]; };
namespace std {
template<> Elem12* _Copy_opt<Elem12*, Elem12*, forward_iterator_tag>(Elem12*, Elem12*, Elem12*, forward_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);
}
// FUNCTION: 0x004E4650 std::_Copy_opt<Elem12*>
template Elem12* std::_Copy_opt(Elem12*, Elem12*, Elem12*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
