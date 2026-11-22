#pragma inline_depth(255)
#include <windows.h>
// The specialized string vector keeps its four-word layout and uses the
// out-of-line destructor present in the original cleanup loop.
#define pad pad[4]; __declspec(noinline) ~vector(); typedef int unused_pad_type
#include "ECBase/ECString.h"
#undef pad
#include <utility>
// This header carries private declarations of its dependencies.
namespace BindRecordLayout {
#include "CutscenePlayer/BindRecord.h"
}
namespace CutscenePlayer { using BindRecordLayout::CutscenePlayer::BindRecord; }
namespace std {
template<> inline void allocator<CutscenePlayer::BindRecord>::destroy(CutscenePlayer::BindRecord* p) {
    reinterpret_cast<vector<wstring>*>(&p->animationTreeNames)->~vector();
}
}
// FUNCTION: 0x007DE860 std::vector<CutscenePlayer::BindRecord>::_Tidy
template void std::vector<CutscenePlayer::BindRecord>::_Tidy();

