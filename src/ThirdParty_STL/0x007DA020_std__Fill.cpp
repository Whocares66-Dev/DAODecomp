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

namespace std {
template<> void _Fill<CutscenePlayer::BindRecord*, CutscenePlayer::BindRecord>(
    CutscenePlayer::BindRecord* first, CutscenePlayer::BindRecord* last,
    const CutscenePlayer::BindRecord& value)
{
    for (; first != last; ++first)
        first->operator=(const_cast<CutscenePlayer::BindRecord*>(&value));
}
}
// FUNCTION: 0x007DA020 std::_Fill<CutscenePlayer::BindRecord*>
void* g_0_0 = (void*)(void(*)(CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,const CutscenePlayer::BindRecord&))&std::_Fill<CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord >;


