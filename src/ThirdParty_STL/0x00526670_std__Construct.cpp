#include <memory>
#include <utility>

// Stand-in for the wide string: 0x1c bytes, its copy constructor is the out-of-line one at 0x004C2510.
namespace std {
struct wstring {
    wstring(const wstring& other);
    ~wstring();
    int pad0[7];
};
}
namespace GUI { struct AtlasEntry { int a, b, c, d, e;
}; }

typedef std::pair<const std::wstring, GUI::AtlasEntry> AtlasPair;
// FUNCTION: 0x00526670 std::_Construct
template void std::_Construct<AtlasPair, AtlasPair>(AtlasPair*, const AtlasPair&);
