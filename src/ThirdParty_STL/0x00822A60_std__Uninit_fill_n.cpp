#include <memory>
struct Tail { float g,h,i,j,k,l; Tail(const Tail& x): g(x.g),h(x.h),i(x.i),j(x.j),k(x.k),l(x.l) {} };
struct Elem48 { float a; int b,c,d,e,f; Tail tail; };
// FUNCTION: 0x00822A60 std::_Uninit_fill_n
template void std::_Uninit_fill_n(Elem48*, unsigned int, const Elem48&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
