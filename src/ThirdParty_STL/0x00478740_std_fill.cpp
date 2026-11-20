#include <algorithm>
namespace std {
// Stand-in for the game's wstring: 0x1c bytes; its operator= is out of line in the game (0x004C2AB0), not inlined.
struct wstring {
    int pad[7];
    wstring& operator=(const wstring& right);
};
}
struct PrereqItem {
    std::wstring first;
    int unk1C;
    int unk20;
    std::wstring second;
};
namespace std {
// Explicit specialization: the library's std::fill<PrereqItem*,PrereqItem> body is the loop itself, not a jump to _Fill.
template<> void fill<PrereqItem*, PrereqItem>(PrereqItem* first, PrereqItem* last, const PrereqItem& value) {
    for (; first != last; ++first)
        *first = value;
}
}
// FUNCTION: 0x00478740 std::fill<PrereqItem*,PrereqItem>
