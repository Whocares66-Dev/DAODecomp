#include <memory>
struct Elem12 { float x, y, z; Elem12(const Elem12& o) : x(o.x), y(o.y), z(o.z) {} };
// FUNCTION: 0x00A47780 std::_Uninit_fill_n<Elem12*>
void* force_it = (void*)(void(*)(Elem12*,unsigned int,const Elem12&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Elem12*,unsigned int,Elem12>;
