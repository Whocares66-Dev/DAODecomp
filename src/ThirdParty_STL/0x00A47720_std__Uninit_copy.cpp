#include <vector>
#include <memory>
struct Elem12 { float x, y, z; Elem12(const Elem12& o) : x(o.x), y(o.y), z(o.z) {} };
// FUNCTION: 0x00A47720 std::_Uninit_copy<Elem12*,Elem12*>
template Elem12* std::_Uninit_copy(Elem12*, Elem12*, Elem12*, std::allocator<Elem12>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
