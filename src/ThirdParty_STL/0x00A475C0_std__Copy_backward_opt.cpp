#include <algorithm>
struct Elem12 { float d[3]; Elem12& operator=(const Elem12& x) { d[0]=x.d[0]; d[1]=x.d[1]; d[2]=x.d[2]; return *this; } };
// FUNCTION: 0x00A475C0 std::_Copy_backward_opt<Elem12*, Elem12*>
template Elem12* std::_Copy_backward_opt(Elem12*, Elem12*, Elem12*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

