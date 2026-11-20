#include <algorithm>
namespace std {
struct wstring {
    int data[7];
    wstring& operator=(const wstring&);
};
}
namespace GUI { namespace HeadPreset {
struct MaterialValue { std::wstring name; std::wstring value; int unk38; float unk3C; };
}}
// FUNCTION: 0x007B2860 std::_Fill<GUI::HeadPreset::MaterialValue *,GUI::HeadPreset::MaterialValue>
template void std::_Fill<GUI::HeadPreset::MaterialValue*, GUI::HeadPreset::MaterialValue>(GUI::HeadPreset::MaterialValue*, GUI::HeadPreset::MaterialValue*, const GUI::HeadPreset::MaterialValue&);
