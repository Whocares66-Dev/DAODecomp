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
template<>
inline CutscenePlayer::BindRecord* _Copy_backward_opt<CutscenePlayer::BindRecord*, CutscenePlayer::BindRecord*, forward_iterator_tag>(
    CutscenePlayer::BindRecord* first, CutscenePlayer::BindRecord* last,
    CutscenePlayer::BindRecord* dest, forward_iterator_tag,
    _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag)
{
    while (first != last)
        (--dest)->operator=(static_cast<void*>(--last));
    return dest;
}
template<>
inline CutscenePlayer::BindRecord* _Copy_backward_opt<CutscenePlayer::BindRecord*, CutscenePlayer::BindRecord*, random_access_iterator_tag>(
    CutscenePlayer::BindRecord* first, CutscenePlayer::BindRecord* last,
    CutscenePlayer::BindRecord* dest, random_access_iterator_tag,
    _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag)
{
    CutscenePlayer::BindRecord* result = dest - (last - first);
    _Copy_backward_opt(first, last, dest, forward_iterator_tag(),
        _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return result;
}
}
// FUNCTION: 0x007D7BF0 std::_Copy_backward_opt<CutscenePlayer::BindRecord*>
void* g_0_0 = (void*)(CutscenePlayer::BindRecord*(*)(CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord* >;
void* g_0_1 = (void*)(CutscenePlayer::BindRecord*(*)(CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,std::random_access_iterator_tag >;
void* g_0_2 = (void*)(CutscenePlayer::BindRecord*(*)(CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,std::random_access_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,std::random_access_iterator_tag >;
void* g_0_3 = (void*)(CutscenePlayer::BindRecord*(*)(CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,std::forward_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,std::forward_iterator_tag >;
void* g_0_4 = (void*)(CutscenePlayer::BindRecord*(*)(CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,std::forward_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*,std::forward_iterator_tag >;
