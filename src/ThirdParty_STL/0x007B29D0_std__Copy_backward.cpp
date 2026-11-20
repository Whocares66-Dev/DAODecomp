#include <algorithm>
namespace GUI { struct HeadPreset { struct Texture { int data[21]; }; }; }
template<> GUI::HeadPreset::Texture* __cdecl std::_Copy_backward_opt<GUI::HeadPreset::Texture*, GUI::HeadPreset::Texture*, std::forward_iterator_tag>(GUI::HeadPreset::Texture*, GUI::HeadPreset::Texture*, GUI::HeadPreset::Texture*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
namespace std {
template<class T> T* _Copy_backward(T* first, T* last, T* destEnd) {
    int local4 = 0;
    int local8 = 0;
    _Copy_backward_opt(first, last, destEnd, forward_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return destEnd - (last - first);
}
}
// FUNCTION: 0x007B29D0 std::_Copy_backward<GUI::HeadPreset::Texture *,GUI::HeadPreset::Texture *>
template GUI::HeadPreset::Texture* std::_Copy_backward(GUI::HeadPreset::Texture*, GUI::HeadPreset::Texture*, GUI::HeadPreset::Texture*);
