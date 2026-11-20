namespace std { struct wstring { int d[7]; ~wstring(); }; }
struct Item { std::wstring a; std::wstring b; ~Item() {} };
namespace std { template<class T> void _Destroy_range(T* first, T* last) { for (; first != last; first = (T*)((char*)first + 0x38)) first->~T(); } }
// FUNCTION: 0x005D8090 std::_Destroy_range<Item *>
template void std::_Destroy_range<Item>(Item*, Item*);
