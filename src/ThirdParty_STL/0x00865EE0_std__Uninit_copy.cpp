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

struct Elem12 { int d[3];   bool operator==(const Elem12& o) const { return d[0] == o.d[0]; } bool operator<(const Elem12& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00865EE0 std::_Uninit_copy<Elem12*>
void* g_0_0 = (void*)(Elem12*(*)(Elem12*,Elem12*,Elem12*,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<Elem12*,Elem12* >;
void* g_0_1 = (void*)(Elem12*(*)(Elem12*,Elem12*,Elem12*,std::allocator<Elem12 >&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<Elem12*,Elem12*,std::allocator<Elem12 > >;
void* g_0_2 = (void*)(Elem12*(*)(Elem12*,Elem12*,Elem12*,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<Elem12*,Elem12* >;
void* g_0_3 = (void*)(Elem12*(*)(Elem12*,Elem12*,Elem12*,std::allocator<Elem12 >&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<Elem12*,Elem12*,std::allocator<Elem12 > >;
