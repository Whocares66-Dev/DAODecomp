#include <algorithm>

// The shared string declaration supplies the layout; retain its out-of-line
// assignment operation without adding an instance member.
#define pad pad[7]; wstring& operator=(const wstring&); typedef int AssignmentPadding
#include "EC/Cutscene/Actor/ClipRecord.h"
#undef pad

// FUNCTION: 0x007CDA70 std::_Copy_backward_opt<EC::Cutscene::Actor::ClipRecord*,EC::Cutscene::Actor::ClipRecord*>
template EC::Cutscene::Actor::ClipRecord* __cdecl std::_Copy_backward_opt(EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
