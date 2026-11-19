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
// FUNCTION: 0x00765CC0 std::_Copy_backward_opt<GameModePartyPicker::StageEntry*>
void* g_0_0 = (void*)(GameModePartyPicker::StageEntry*(*)(GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry* >;
void* g_0_1 = (void*)(GameModePartyPicker::StageEntry*(*)(GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,std::random_access_iterator_tag >;
void* g_0_2 = (void*)(GameModePartyPicker::StageEntry*(*)(GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,std::random_access_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,std::random_access_iterator_tag >;
void* g_0_3 = (void*)(GameModePartyPicker::StageEntry*(*)(GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,std::forward_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,std::forward_iterator_tag >;
void* g_0_4 = (void*)(GameModePartyPicker::StageEntry*(*)(GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,std::forward_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,std::forward_iterator_tag >;
