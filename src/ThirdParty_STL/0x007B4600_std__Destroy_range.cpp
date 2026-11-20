namespace std { struct wstring { int d[7]; ~wstring(); };
template<class T> void _Destroy_range(T* first, T* last) { for (; first != last; ++first) first->~T(); } }
namespace GUI { namespace HeadPreset {
// Element: two wstrings (+0x00, +0x1c) and 0x14 bytes of other fields; 0x4c bytes in all.
struct MaterialVector { std::wstring a; std::wstring b; int tail[5]; };
} }
// FUNCTION: 0x007B4600 std::_Destroy_range<GUI::HeadPreset::MaterialVector *>
template void std::_Destroy_range<GUI::HeadPreset::MaterialVector>(GUI::HeadPreset::MaterialVector*, GUI::HeadPreset::MaterialVector*);
