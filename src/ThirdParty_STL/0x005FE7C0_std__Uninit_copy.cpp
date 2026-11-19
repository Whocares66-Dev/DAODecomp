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
// FUNCTION: 0x005FE7C0 std::_Uninit_copy<CCModule::TagIndexEntry*>
void* g_0_0 = (void*)(CCModule::TagIndexEntry*(*)(CCModule::TagIndexEntry*,CCModule::TagIndexEntry*,CCModule::TagIndexEntry*,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<CCModule::TagIndexEntry*,CCModule::TagIndexEntry* >;
void* g_0_1 = (void*)(CCModule::TagIndexEntry*(*)(CCModule::TagIndexEntry*,CCModule::TagIndexEntry*,CCModule::TagIndexEntry*,std::allocator<CCModule::TagIndexEntry >&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<CCModule::TagIndexEntry*,CCModule::TagIndexEntry*,std::allocator<CCModule::TagIndexEntry > >;
void* g_0_2 = (void*)(CCModule::TagIndexEntry*(*)(CCModule::TagIndexEntry*,CCModule::TagIndexEntry*,CCModule::TagIndexEntry*,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<CCModule::TagIndexEntry*,CCModule::TagIndexEntry* >;
void* g_0_3 = (void*)(CCModule::TagIndexEntry*(*)(CCModule::TagIndexEntry*,CCModule::TagIndexEntry*,CCModule::TagIndexEntry*,std::allocator<CCModule::TagIndexEntry >&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<CCModule::TagIndexEntry*,CCModule::TagIndexEntry*,std::allocator<CCModule::TagIndexEntry > >;
