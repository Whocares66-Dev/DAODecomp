#include <vector>
#include <string>
#include "CutscenePlayer/BindRecord.h"  // verified class header (tools/adopt.py)
namespace std {
template<> vector<wstring>::~vector();
}
namespace std {
template<class Iter, class Alloc> void __stdcall _Destroy_range(Iter first, Iter last) {
    for (; first != last; ++first)
        reinterpret_cast<std::vector<std::wstring>*>(&first->animationTreeNames)->~vector();
}
}
// FUNCTION: 0x007DD460 std::_Destroy_range<CutscenePlayer::BindRecord*>
template void __stdcall std::_Destroy_range<CutscenePlayer::BindRecord*, std::allocator<CutscenePlayer::BindRecord> >(CutscenePlayer::BindRecord*, CutscenePlayer::BindRecord*);
