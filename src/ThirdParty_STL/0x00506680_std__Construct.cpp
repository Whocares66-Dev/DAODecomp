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

// FUNCTION: 0x00506680 std::_Construct
template void std::_Construct<std::pair<const std::wstring, unsigned int>, std::pair<const std::wstring, unsigned int> >(std::pair<const std::wstring, unsigned int>*, const std::pair<const std::wstring, unsigned int>&);
