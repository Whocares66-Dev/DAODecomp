namespace std { struct wstring { int d[7]; ~wstring(); };
template<class T> void _Destroy_range(T* first, T* last) { for (; first != last; ++first) first->~T(); } }
namespace GUI { namespace HeadPreset {
struct Texture { std::wstring a; std::wstring b; std::wstring c; };
} }
// FUNCTION: 0x007B4670 std::_Destroy_range<GUI::HeadPreset::Texture *>
template void std::_Destroy_range<GUI::HeadPreset::Texture>(GUI::HeadPreset::Texture*, GUI::HeadPreset::Texture*);
