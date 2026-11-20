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
namespace CCModule { struct AreaListEntry { int data[11]; AreaListEntry(const AreaListEntry& other); ~AreaListEntry(); }; }
// FUNCTION: 0x00603790 std::_Uninit_fill_n<CCModule::AreaListEntry*>
void* g_0_0 = (void*)(void(*)(CCModule::AreaListEntry*,unsigned int,const CCModule::AreaListEntry&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<CCModule::AreaListEntry*,unsigned int,CCModule::AreaListEntry>;
void* g_0_1 = (void*)(void(*)(CCModule::AreaListEntry*,unsigned int,const CCModule::AreaListEntry&,std::allocator<CCModule::AreaListEntry>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<CCModule::AreaListEntry*,unsigned int,CCModule::AreaListEntry,std::allocator<CCModule::AreaListEntry> >;
void* g_0_2 = (void*)(void(*)(CCModule::AreaListEntry*,unsigned int,const CCModule::AreaListEntry&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<CCModule::AreaListEntry*,unsigned int,CCModule::AreaListEntry>;
void* g_0_3 = (void*)(void(*)(CCModule::AreaListEntry*,unsigned int,const CCModule::AreaListEntry&,std::allocator<CCModule::AreaListEntry>&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<CCModule::AreaListEntry*,unsigned int,CCModule::AreaListEntry,std::allocator<CCModule::AreaListEntry> >;
