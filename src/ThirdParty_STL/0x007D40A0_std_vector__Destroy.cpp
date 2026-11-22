// Keep the STL string typedef separate from the string declaration supplied by the verified header.
#define wstring _STL_wstring
#include <vector>
#undef wstring
#include "EC/Cutscene/Actor/ClipRecord.h"

// FUNCTION: 0x007D40A0 std::vector<EC::Cutscene::Actor::ClipRecord>::_Destroy
template void std::vector<EC::Cutscene::Actor::ClipRecord>::_Destroy(EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*);

