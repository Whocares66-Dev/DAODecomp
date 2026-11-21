// Candidate for 0x007CEFC0 std::_Copy<EC.Cutscene.Actor.ClipRecord*>. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

// FUNCTION: 0x007CEFC0 std::_Copy<EC.Cutscene.Actor.ClipRecord*>
#include <algorithm>
#include "EC/Cutscene/Actor/ClipRecord.h"  // verified class header (tools/adopt.py)

namespace EC { namespace Cutscene { namespace Actor {

}}}

namespace std {
template<class I, class O> O _Copy_opt(I, I, O, random_access_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);
template<class T> T* _Copy(T* first, T* last, T* dest) {
    _Copy_opt(first, last, dest, random_access_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return dest + (last - first);
}
}
template EC::Cutscene::Actor::ClipRecord* std::_Copy<EC::Cutscene::Actor::ClipRecord>(EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*);
