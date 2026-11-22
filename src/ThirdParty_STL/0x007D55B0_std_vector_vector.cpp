// Isolate the compiler's string typedef from the verified string declaration.
#define wstring VC8WideString
#include <vector>
#undef wstring
#include "EC/Cutscene/Actor/ClipRecord.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x007D55B0 std::vector<EC::Cutscene::Actor::ClipRecord>::~vector
template std::vector<EC::Cutscene::Actor::ClipRecord>::~vector();
