#include <algorithm>
namespace std { struct wstring { int pad[7]; wstring& operator=(const wstring&); }; }
struct OnlineRec40A { char unk0; char pad1[3]; int unk4; std::wstring unk8; std::wstring unk24; };
namespace std {
// FUNCTION: 0x004786B0 std::fill<OnlineRec40A*,OnlineRec40A>
template<> void fill<OnlineRec40A*, OnlineRec40A>(OnlineRec40A* first, OnlineRec40A* last, const OnlineRec40A& value) {
 if (first != last) do { first->unk0=value.unk0; first->unk4=value.unk4; first->unk8=value.unk8; first->unk24=value.unk24; ++first; } while(first != last);
}
}
