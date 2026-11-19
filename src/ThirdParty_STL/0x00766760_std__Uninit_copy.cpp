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

namespace GameModePartyPicker { struct StageEntry { int d[13];   bool operator==(const StageEntry& o) const { return d[0] == o.d[0]; } bool operator<(const StageEntry& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00766760 std::_Uninit_copy<GameModePartyPicker::StageEntry*>
void* g_0_0 = (void*)(GameModePartyPicker::StageEntry*(*)(GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry* >;
void* g_0_1 = (void*)(GameModePartyPicker::StageEntry*(*)(GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,std::allocator<GameModePartyPicker::StageEntry >&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,std::allocator<GameModePartyPicker::StageEntry > >;
void* g_0_2 = (void*)(GameModePartyPicker::StageEntry*(*)(GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry* >;
void* g_0_3 = (void*)(GameModePartyPicker::StageEntry*(*)(GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,std::allocator<GameModePartyPicker::StageEntry >&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,std::allocator<GameModePartyPicker::StageEntry > >;
