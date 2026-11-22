#define wstring VC8_wstring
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
#undef wstring
#include "EC/Cutscene/Actor/ClipRecord.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x007D41C0 std::vector<EC::Cutscene::Actor::ClipRecord>::_Ucopy
template EC::Cutscene::Actor::ClipRecord* std::vector<EC::Cutscene::Actor::ClipRecord>::_Ucopy(EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*);
