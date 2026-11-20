// Candidate for 0x004FEB10 std::fill<Graphics::MaterialTextureDeclaration*,Graphics::MaterialTextureDeclaration>.
// Element: 0x40 bytes; int at +0, std::wstring at +4 and +0x20, int at +0x3c (implicit operator= copies members in order).
// std::wstring stand-in: 0x1c bytes, its operator= is out of line (0x004C2AB0), so the copy calls it.
#include <algorithm>

namespace std {
class wstring {
public:
    int pad[7];
    wstring& operator=(const wstring& other);
};
}

namespace Graphics {
struct MaterialTextureDeclaration {
    int unk00;
    std::wstring name;     // +0x04
    std::wstring path;     // +0x20
    int unk3C;             // +0x3C
};
}

// FUNCTION: 0x004FEB10 std::_Fill<Graphics::MaterialTextureDeclaration *,Graphics::MaterialTextureDeclaration>
template void std::_Fill<Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration>(
    Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*, const Graphics::MaterialTextureDeclaration&);
