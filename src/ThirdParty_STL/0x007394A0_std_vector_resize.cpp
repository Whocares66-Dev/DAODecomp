#include <vector>
#include <string>
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::~basic_string();
namespace GUICharGen {
struct SliderEntry {
    int unk0[3];
    std::wstring text;
    int unk28[10];
};
}
// FUNCTION: 0x007394A0 std::vector<GUICharGen::SliderEntry>::resize
template void std::vector<GUICharGen::SliderEntry>::resize(unsigned int, GUICharGen::SliderEntry);

