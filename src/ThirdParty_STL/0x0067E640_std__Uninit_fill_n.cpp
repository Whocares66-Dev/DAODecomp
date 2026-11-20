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

namespace CCArea { struct StageEntry { int data[20]; StageEntry(const StageEntry& other); ~StageEntry(); }; }
// FUNCTION: 0x0067E640 std::_Uninit_fill_n<CCArea::StageEntry*>
void* g_0_0 = (void*)(void(*)(CCArea::StageEntry*,unsigned int,const CCArea::StageEntry&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<CCArea::StageEntry*,unsigned int,CCArea::StageEntry>;
void* g_0_1 = (void*)(void(*)(CCArea::StageEntry*,unsigned int,const CCArea::StageEntry&,std::allocator<CCArea::StageEntry>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<CCArea::StageEntry*,unsigned int,CCArea::StageEntry,std::allocator<CCArea::StageEntry> >;
void* g_0_2 = (void*)(void(*)(CCArea::StageEntry*,unsigned int,const CCArea::StageEntry&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<CCArea::StageEntry*,unsigned int,CCArea::StageEntry>;
void* g_0_3 = (void*)(void(*)(CCArea::StageEntry*,unsigned int,const CCArea::StageEntry&,std::allocator<CCArea::StageEntry>&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<CCArea::StageEntry*,unsigned int,CCArea::StageEntry,std::allocator<CCArea::StageEntry> >;
