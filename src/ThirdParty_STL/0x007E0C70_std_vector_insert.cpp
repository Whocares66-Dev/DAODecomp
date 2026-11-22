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
#include "CutscenePlayer/BindRecord.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x007E0C70 std::vector<CutscenePlayer::BindRecord>::insert
template std::vector<CutscenePlayer::BindRecord>::iterator std::vector<CutscenePlayer::BindRecord>::insert(iterator, const CutscenePlayer::BindRecord&);
template void std::vector<CutscenePlayer::BindRecord>::insert(iterator, size_type, const CutscenePlayer::BindRecord&);
