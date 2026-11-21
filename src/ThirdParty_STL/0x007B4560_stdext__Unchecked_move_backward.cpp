#include <vector>
#include <string>
#include <algorithm>
#include <utility>
namespace GUI { namespace HeadPreset {
struct Texture {
    std::wstring a, b, c;
    Texture();
    ~Texture();
    Texture& operator=(const Texture&);
    bool operator==(const Texture&) const;
    bool operator<(const Texture&) const;
};
} }
// FUNCTION: 0x007B4560 stdext::_Unchecked_move_backward<GUI::HeadPreset::Texture*,GUI::HeadPreset::Texture*>
GUI::HeadPreset::Texture* (*g_move_backward)(GUI::HeadPreset::Texture*, GUI::HeadPreset::Texture*, GUI::HeadPreset::Texture*) =
    &stdext::_Unchecked_move_backward<GUI::HeadPreset::Texture*, GUI::HeadPreset::Texture*>;
