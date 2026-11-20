#include <algorithm>
namespace GUICharGen { struct SliderEntry { int d[20]; SliderEntry& operator=(const SliderEntry&); }; }
namespace std {
template<> GUICharGen::SliderEntry* __cdecl _Copy_backward_opt<GUICharGen::SliderEntry*, GUICharGen::SliderEntry*, forward_iterator_tag>(GUICharGen::SliderEntry*, GUICharGen::SliderEntry*, GUICharGen::SliderEntry*, forward_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);
}
// FUNCTION: 0x007360E0 std::_Copy_backward_opt<GUICharGen::SliderEntry *,GUICharGen::SliderEntry *>
template GUICharGen::SliderEntry* __cdecl std::_Copy_backward_opt(GUICharGen::SliderEntry*, GUICharGen::SliderEntry*, GUICharGen::SliderEntry*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
