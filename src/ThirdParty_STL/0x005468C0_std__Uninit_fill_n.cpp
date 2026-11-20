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

struct Elem20 { int d[5];   bool operator==(const Elem20& o) const { return d[0] == o.d[0]; } bool operator<(const Elem20& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x005468C0 std::_Uninit_fill_n<?*,unsigned int,?>
void* g_0_0 = (void*)(void(*)(Elem20*,unsigned int,const Elem20&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Elem20*,unsigned int,Elem20 >;
void* g_0_1 = (void*)(void(*)(Elem20*,unsigned int,const Elem20&,std::allocator<Elem20 >&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Elem20*,unsigned int,Elem20,std::allocator<Elem20 > >;
void* g_0_2 = (void*)(void(*)(Elem20*,unsigned int,const Elem20&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Elem20*,unsigned int,Elem20 >;
void* g_0_3 = (void*)(void(*)(Elem20*,unsigned int,const Elem20&,std::allocator<Elem20 >&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Elem20*,unsigned int,Elem20,std::allocator<Elem20 > >;
