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

namespace ECBase { struct ECString { int unk0; }; template<class T> struct ECDynArray { int unk0[4]; ~ECDynArray(); }; }
namespace CutscenePlayer { struct BindRecord { int unk0[15]; ECBase::ECDynArray<ECBase::ECString> animationTreeNames; BindRecord(const BindRecord&); }; }
// FUNCTION: 0x007D7C40 std::_Uninit_copy<CutscenePlayer::BindRecord*>
void* g_0_0 = (void*)(CutscenePlayer::BindRecord*(*)(CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord* >;
void* g_0_1 = (void*)(CutscenePlayer::BindRecord*(*)(CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,std::allocator<CutscenePlayer::BindRecord >&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,std::allocator<CutscenePlayer::BindRecord > >;
void* g_0_2 = (void*)(CutscenePlayer::BindRecord*(*)(CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord* >;
void* g_0_3 = (void*)(CutscenePlayer::BindRecord*(*)(CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,std::allocator<CutscenePlayer::BindRecord >&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,std::allocator<CutscenePlayer::BindRecord > >;


