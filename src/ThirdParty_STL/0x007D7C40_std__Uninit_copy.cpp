#include "ECBase/ECString.h"
// Rename the header's legacy placeholder once; subsequent uses name the real class.
#pragma push_macro("ECString")
#pragma push_macro("unk0")
#define ECString BindRecordHeaderECStringPlaceholder
#define unk0 unk0; __pragma(pop_macro("ECString")) __pragma(pop_macro("unk0"))
// The array owns its elements and releases them during copy rollback.
#define ECDynArray(...) ECDynArray(__VA_ARGS__); ~ECDynArray()
#include "CutscenePlayer/BindRecord.h"
#undef ECDynArray

namespace std {
template<> inline void _Construct(CutscenePlayer::BindRecord* dest,
                                  const CutscenePlayer::BindRecord& src) {
    void* storage = dest;
    ::new (storage) CutscenePlayer::BindRecord(&src);
}
}

// FUNCTION: 0x007D7C40 std::_Uninit_copy<CutscenePlayer::BindRecord*>
void* g_0_0 = (void*)(CutscenePlayer::BindRecord*(*)(CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord* >;
void* g_0_1 = (void*)(CutscenePlayer::BindRecord*(*)(CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,std::allocator<CutscenePlayer::BindRecord >&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,std::allocator<CutscenePlayer::BindRecord > >;
void* g_0_2 = (void*)(CutscenePlayer::BindRecord*(*)(CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord* >;
void* g_0_3 = (void*)(CutscenePlayer::BindRecord*(*)(CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,std::allocator<CutscenePlayer::BindRecord >&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,std::allocator<CutscenePlayer::BindRecord > >;
