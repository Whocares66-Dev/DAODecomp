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

namespace CCModule { struct TagIndexEntry { int d[34];   bool operator==(const TagIndexEntry& o) const { return d[0] == o.d[0]; } bool operator<(const TagIndexEntry& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x005FEA90 std::_Uninit_fill_n<CCModule::TagIndexEntry*>
void* g_0_0 = (void*)(void(*)(CCModule::TagIndexEntry*,unsigned int,const CCModule::TagIndexEntry&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<CCModule::TagIndexEntry*,unsigned int,CCModule::TagIndexEntry >;
void* g_0_1 = (void*)(void(*)(CCModule::TagIndexEntry*,unsigned int,const CCModule::TagIndexEntry&,std::allocator<CCModule::TagIndexEntry >&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<CCModule::TagIndexEntry*,unsigned int,CCModule::TagIndexEntry,std::allocator<CCModule::TagIndexEntry > >;
void* g_0_2 = (void*)(void(*)(CCModule::TagIndexEntry*,unsigned int,const CCModule::TagIndexEntry&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<CCModule::TagIndexEntry*,unsigned int,CCModule::TagIndexEntry >;
void* g_0_3 = (void*)(void(*)(CCModule::TagIndexEntry*,unsigned int,const CCModule::TagIndexEntry&,std::allocator<CCModule::TagIndexEntry >&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<CCModule::TagIndexEntry*,unsigned int,CCModule::TagIndexEntry,std::allocator<CCModule::TagIndexEntry > >;
