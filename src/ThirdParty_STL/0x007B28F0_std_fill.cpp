#include <string>
#include <algorithm>

namespace GUI { namespace HeadPreset {
struct Texture {
    std::wstring a;
    std::wstring b;
    std::wstring c;
};
} }

template<> std::wstring& std::wstring::operator=(const std::wstring&);

namespace std {
// FUNCTION: 0x007B28F0 std::fill<GUI::HeadPreset::Texture *,GUI::HeadPreset::Texture>
// The header's fill() is inline and forwards to _Fill; the exe has the loop in fill itself.
template<> inline void fill<GUI::HeadPreset::Texture*, GUI::HeadPreset::Texture>(
    GUI::HeadPreset::Texture* first, GUI::HeadPreset::Texture* last,
    const GUI::HeadPreset::Texture& value) {
    for (; first != last; ++first)
        *first = value;
}
}

void* g_fill_texture = (void*)(void(*)(GUI::HeadPreset::Texture*, GUI::HeadPreset::Texture*, const GUI::HeadPreset::Texture&))&std::fill<GUI::HeadPreset::Texture*, GUI::HeadPreset::Texture>;
