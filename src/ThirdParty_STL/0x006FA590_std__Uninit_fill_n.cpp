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

namespace CSAreaList { struct Entry { int d[18];   bool operator==(const Entry& o) const { return d[0] == o.d[0]; } bool operator<(const Entry& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x006FA590 std::_Uninit_fill_n<CSAreaList::Entry*>
void* g_0_0 = (void*)(void(*)(CSAreaList::Entry*,unsigned int,const CSAreaList::Entry&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<CSAreaList::Entry*,unsigned int,CSAreaList::Entry >;
void* g_0_1 = (void*)(void(*)(CSAreaList::Entry*,unsigned int,const CSAreaList::Entry&,std::allocator<CSAreaList::Entry >&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<CSAreaList::Entry*,unsigned int,CSAreaList::Entry,std::allocator<CSAreaList::Entry > >;
void* g_0_2 = (void*)(void(*)(CSAreaList::Entry*,unsigned int,const CSAreaList::Entry&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<CSAreaList::Entry*,unsigned int,CSAreaList::Entry >;
void* g_0_3 = (void*)(void(*)(CSAreaList::Entry*,unsigned int,const CSAreaList::Entry&,std::allocator<CSAreaList::Entry >&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<CSAreaList::Entry*,unsigned int,CSAreaList::Entry,std::allocator<CSAreaList::Entry > >;
