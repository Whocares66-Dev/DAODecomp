#include <string>
#include <vector>
#include "CutscenePlayer/BindRecord.h"

namespace std {
template<> vector<wstring>::~vector();

template<> inline void _Construct(CutscenePlayer::BindRecord* dest, const CutscenePlayer::BindRecord& src)
{
    void* storage = dest;
    ::new (storage) CutscenePlayer::BindRecord(&src);
}

template<> inline void _Destroy(CutscenePlayer::BindRecord* record)
{
    typedef vector<wstring> Names;
    reinterpret_cast<Names*>(&record->animationTreeNames)->~Names();
}
}

// FUNCTION: 0x007DA050 std::_Uninit_fill_n<CutscenePlayer::BindRecord*>
void* g_0_0 = (void*)(void(*)(CutscenePlayer::BindRecord*,unsigned int,const CutscenePlayer::BindRecord&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<CutscenePlayer::BindRecord*,unsigned int,CutscenePlayer::BindRecord>;
