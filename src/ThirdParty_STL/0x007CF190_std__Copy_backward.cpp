#include <algorithm>
namespace EC { namespace Cutscene { struct Actor { struct BlendGadRecord { int data[9]; }; }; } }
template<> EC::Cutscene::Actor::BlendGadRecord* __cdecl std::_Copy_backward_opt<EC::Cutscene::Actor::BlendGadRecord*, EC::Cutscene::Actor::BlendGadRecord*, std::forward_iterator_tag>(EC::Cutscene::Actor::BlendGadRecord*, EC::Cutscene::Actor::BlendGadRecord*, EC::Cutscene::Actor::BlendGadRecord*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
namespace std {
template<class T> T* _Copy_backward(T* first, T* last, T* destEnd) {
    int local4 = 0;
    int local8 = 0;
    _Copy_backward_opt(first, last, destEnd, forward_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return destEnd - (last - first);
}
}
// FUNCTION: 0x007CF190 std::_Copy_backward<EC::Cutscene::Actor::BlendGadRecord*>
template EC::Cutscene::Actor::BlendGadRecord* std::_Copy_backward(EC::Cutscene::Actor::BlendGadRecord*, EC::Cutscene::Actor::BlendGadRecord*, EC::Cutscene::Actor::BlendGadRecord*);
