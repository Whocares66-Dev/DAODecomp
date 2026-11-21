#include <algorithm>
#include "EC/Cutscene/Actor/ClipRecord.h"  // verified class header (tools/adopt.py)

namespace EC { namespace Cutscene { namespace Actor {

}}}

namespace std {
template<class I, class O> O _Copy_backward_opt(I, I, O, forward_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);
template<class T> T* _Copy_backward(T* first, T* last, T* destEnd) {
    int local4 = 0;
    int local8 = 0;
    _Copy_backward_opt(first, last, destEnd, forward_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return destEnd - (last - first);
}
}

// FUNCTION: 0x007CF130 std::_Copy_backward<EC::Cutscene::Actor::ClipRecord*>
template EC::Cutscene::Actor::ClipRecord* std::_Copy_backward(EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*);
