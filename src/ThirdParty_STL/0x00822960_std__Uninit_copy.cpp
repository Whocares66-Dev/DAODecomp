#include <memory>
struct Inner { float g,h,i,j,k,l; Inner(const Inner& x) : g(x.g),h(x.h),i(x.i),j(x.j),k(x.k),l(x.l) {} };
struct Elem48 { float a; int b,c,d,e,f; Inner z; };
// FUNCTION: 0x00822960 std::_Uninit_copy
 template Elem48* std::_Uninit_copy(Elem48*, Elem48*, Elem48*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
