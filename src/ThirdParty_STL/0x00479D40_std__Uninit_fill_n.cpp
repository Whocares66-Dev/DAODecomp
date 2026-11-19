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

struct OnlineRec84 { int d[33];   bool operator==(const OnlineRec84& o) const { return d[0] == o.d[0]; } bool operator<(const OnlineRec84& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00479D40 std::_Uninit_fill_n<OnlineRec84*>
void* g_0_0 = (void*)(void(*)(OnlineRec84*,unsigned int,const OnlineRec84&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<OnlineRec84*,unsigned int,OnlineRec84 >;
void* g_0_1 = (void*)(void(*)(OnlineRec84*,unsigned int,const OnlineRec84&,std::allocator<OnlineRec84 >&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<OnlineRec84*,unsigned int,OnlineRec84,std::allocator<OnlineRec84 > >;
void* g_0_2 = (void*)(void(*)(OnlineRec84*,unsigned int,const OnlineRec84&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<OnlineRec84*,unsigned int,OnlineRec84 >;
void* g_0_3 = (void*)(void(*)(OnlineRec84*,unsigned int,const OnlineRec84&,std::allocator<OnlineRec84 >&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<OnlineRec84*,unsigned int,OnlineRec84,std::allocator<OnlineRec84 > >;
