// Keep the verified header's string class separate from the VC8 library alias.
#define wstring VC8WString
#include <vector>
#undef wstring
#include "EC/Cutscene/Actor/ClipRecord.h"

// FUNCTION: 0x007D5EC0 std::vector<EC::Cutscene::Actor::ClipRecord>::push_back
template void std::vector<EC::Cutscene::Actor::ClipRecord>::push_back(const EC::Cutscene::Actor::ClipRecord&);
