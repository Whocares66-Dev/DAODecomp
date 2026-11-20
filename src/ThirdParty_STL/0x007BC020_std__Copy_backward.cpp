#include <algorithm>
namespace GUI { namespace HeadPreset { struct ModelWeight { int data[3]; }; } }
template<> GUI::HeadPreset::ModelWeight* __cdecl std::_Copy_backward_opt<GUI::HeadPreset::ModelWeight*, GUI::HeadPreset::ModelWeight*, std::forward_iterator_tag>(GUI::HeadPreset::ModelWeight*, GUI::HeadPreset::ModelWeight*, GUI::HeadPreset::ModelWeight*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
namespace std {
template<class T> T* _Copy_backward(T* first, T* last, T* destEnd) {
    int local4 = 0;
    int local8 = 0;
    _Copy_backward_opt(first, last, destEnd, forward_iterator_tag(), _Nonscalar_ptr_iterator_tag(), _Range_checked_iterator_tag());
    return destEnd - (last - first);
}
}
// FUNCTION: 0x007BC020 std::_Copy_backward<GUI::HeadPreset::ModelWeight *,GUI::HeadPreset::ModelWeight *>
template GUI::HeadPreset::ModelWeight* std::_Copy_backward(GUI::HeadPreset::ModelWeight*, GUI::HeadPreset::ModelWeight*, GUI::HeadPreset::ModelWeight*);
