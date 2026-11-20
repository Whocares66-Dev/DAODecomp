#include <algorithm>
namespace std { struct wstring { int pad[7]; wstring& operator=(const wstring&); }; }
struct OnlineRec68 {
    int unk0; int unk4;
    std::wstring unk8; std::wstring unk24; std::wstring unk40;
    int unk5C; int unk60;
    bool unk64; bool unk65; bool unk66;
};
namespace std {
// FUNCTION: 0x00491B70 std::fill<OnlineRec68*,OnlineRec68>
template<> void fill<OnlineRec68*, OnlineRec68>(OnlineRec68* first, OnlineRec68* last, const OnlineRec68& value) {
    if (first != last) do {
        first->unk0 = value.unk0;
        first->unk4 = value.unk4;
        first->unk8 = value.unk8;
        first->unk24 = value.unk24;
        first->unk40 = value.unk40;
        first->unk5C = value.unk5C;
        first->unk60 = value.unk60;
        first->unk64 = value.unk64;
        first->unk65 = value.unk65;
        first->unk66 = value.unk66;
        ++first;
    } while (first != last);
}
}
