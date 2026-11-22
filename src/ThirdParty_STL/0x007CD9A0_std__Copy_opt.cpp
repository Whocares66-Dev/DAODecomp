#include <algorithm>

// ClipRecord.h supplies the string layout but omits the out-of-line assignment
// used when the STL copies the record's two strings.
#define pad pad[7]; wstring& operator=(const wstring&); typedef int StringStorage
#include "EC/Cutscene/Actor/ClipRecord.h"
#undef pad

// FUNCTION: 0x007CD9A0 std::_Copy_opt<EC::Cutscene::Actor::ClipRecord*,EC::Cutscene::Actor::ClipRecord*>
template EC::Cutscene::Actor::ClipRecord* std::_Copy_opt<EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*>(EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
