namespace std { struct wstring { int d[7]; ~wstring(); }; }
struct Item { std::wstring text; int tail[4]; ~Item() {} };
namespace std { template<class T> void __stdcall _Destroy_range(T* first, T* last) { for (; first != last; ++first) first->~T(); } }
// FUNCTION: 0x005F19B0 std::_Destroy_range<Item *>
template void std::_Destroy_range<Item>(Item*, Item*);