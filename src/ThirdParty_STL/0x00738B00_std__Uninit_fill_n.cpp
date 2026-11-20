#include <vector>
#include <string>
template<> std::basic_string<wchar_t>::~basic_string();
namespace GUICharGen {
struct SliderEntry {
    int unk0;
    unsigned char unk4;
    int unk8;
    std::wstring name;
    int unk28[10];
    SliderEntry(const SliderEntry& other);
};
}
// FUNCTION: 0x00738B00 std::_Uninit_fill_n<GUICharGen::SliderEntry*>
template void std::_Uninit_fill_n(GUICharGen::SliderEntry*, unsigned int, const GUICharGen::SliderEntry&, std::allocator<GUICharGen::SliderEntry>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
