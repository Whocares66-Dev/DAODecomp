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

struct Elem24 { int d[6];   bool operator==(const Elem24& o) const { return d[0] == o.d[0]; } bool operator<(const Elem24& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x007D0050 std::_Uninit_fill_n<Elem24*>
void* g_0_0 = (void*)(void(*)(Elem24*,unsigned int,const Elem24&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Elem24*,unsigned int,Elem24 >;
void* g_0_1 = (void*)(void(*)(Elem24*,unsigned int,const Elem24&,std::allocator<Elem24 >&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Elem24*,unsigned int,Elem24,std::allocator<Elem24 > >;
void* g_0_2 = (void*)(void(*)(Elem24*,unsigned int,const Elem24&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Elem24*,unsigned int,Elem24 >;
void* g_0_3 = (void*)(void(*)(Elem24*,unsigned int,const Elem24&,std::allocator<Elem24 >&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Elem24*,unsigned int,Elem24,std::allocator<Elem24 > >;
