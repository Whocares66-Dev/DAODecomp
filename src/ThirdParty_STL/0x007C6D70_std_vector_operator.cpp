// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x007C6790 std::_Destroy_range<MapTrailPoint*> cannot be right because the real VC8 vector operator= calls std::vector<MapTrailPoint>::_Destroy, whose explicit instantiation already matched at this address in src/ThirdParty_STL/0x007C6790_std__Destroy_range.cpp. Candidate has 0 bytes different; two reference name errors at +0x8d and +0x141.
#include <vector>
#include "MapTrailPoint.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x007C6D70 std::vector<MapTrailPoint>::operator=
template class std::vector<MapTrailPoint>;
