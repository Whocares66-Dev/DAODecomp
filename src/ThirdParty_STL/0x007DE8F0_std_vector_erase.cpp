#include <vector>
#include <string>
#include "CutscenePlayer/BindRecord.h"  // verified class header (tools/adopt.py)
template<> std::vector<std::wstring>::~vector();
template<> inline void std::vector<CutscenePlayer::BindRecord>::_Destroy(pointer first, pointer last)
{
    for (; first != last; ++first)
        reinterpret_cast<std::vector<std::wstring>*>(&first->animationTreeNames)->~vector();
}
// FUNCTION: 0x007DE8F0 std::vector<CutscenePlayer::BindRecord>::erase
template std::vector<CutscenePlayer::BindRecord>::iterator std::vector<CutscenePlayer::BindRecord>::erase(iterator, iterator);
