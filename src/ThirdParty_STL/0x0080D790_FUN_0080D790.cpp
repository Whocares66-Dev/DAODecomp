// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero bytes differ; NAME: 0x0080D6B0 std::_Uninit_fill_n cannot be right because the identical VC8 vector instantiation calls std::vector<MapTrailPoint>::_Ufill as a member, with ecx as this and ret 12; the already matched source for 0x0080D6B0 also instantiates vector::_Ufill. A free declaration would misrepresent its calling convention and class membership.
#include <vector>
#include "MapTrailPoint.h"  // verified class header (tools/adopt.py)

inline MapTrailPoint::~MapTrailPoint() {}

// FUNCTION: 0x0080D790 std::vector<MapTrailPoint>::_Insert_n
template class std::vector<MapTrailPoint>;
