#include <vector>
#include <string>
template<> std::basic_string<wchar_t>::~basic_string();
namespace GUICharGen {
struct SliderEntry {
    int unk0[3];
    std::wstring text;
    int unk28[10];
};
}
// FUNCTION: 0x007390C0 std::vector<GUICharGen::SliderEntry>::erase
template class std::vector<GUICharGen::SliderEntry>;
