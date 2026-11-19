#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

struct Elem48 { int d[12];   bool operator==(const Elem48& o) const { return d[0] == o.d[0]; } bool operator<(const Elem48& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00544DF0 std::_Uninit_copy<Elem48*>
void* g_0_0 = (void*)(Elem48*(*)(Elem48*,Elem48*,Elem48*,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<Elem48*,Elem48* >;
void* g_0_1 = (void*)(Elem48*(*)(Elem48*,Elem48*,Elem48*,std::allocator<Elem48 >&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<Elem48*,Elem48*,std::allocator<Elem48 > >;
void* g_0_2 = (void*)(Elem48*(*)(Elem48*,Elem48*,Elem48*,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<Elem48*,Elem48* >;
void* g_0_3 = (void*)(Elem48*(*)(Elem48*,Elem48*,Elem48*,std::allocator<Elem48 >&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<Elem48*,Elem48*,std::allocator<Elem48 > >;
