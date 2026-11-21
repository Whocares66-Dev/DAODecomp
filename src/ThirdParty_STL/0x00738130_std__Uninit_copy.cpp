#include <vector>
#include <string>
template<> __declspec(noinline) std::basic_string<wchar_t>::~basic_string();
namespace GUICharGen {
struct SliderEntry {
    int unk0, unk4, unk8;
    std::wstring name;
    int rest[10];
    SliderEntry(const SliderEntry& src);
    ~SliderEntry() {}
};
}
// FUNCTION: 0x00738130 std::_Uninit_copy<GUICharGen::SliderEntry *,GUICharGen::SliderEntry *,std::allocator<GUICharGen::SliderEntry> >
template GUICharGen::SliderEntry* std::_Uninit_copy(GUICharGen::SliderEntry*, GUICharGen::SliderEntry*, GUICharGen::SliderEntry*, std::allocator<GUICharGen::SliderEntry>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
