namespace std { struct wstring { int d[7]; ~wstring(); }; }
struct Item { std::wstring a; char pad[0x10]; std::wstring b; char tail[4]; ~Item() {} };
namespace std { template<class T> void _Destroy_range(T* first, T* last) { for (; first != last; first = (T*)((char*)first + 0x48)) first->~T(); } }
// FUNCTION: 0x00573F80 std::_Destroy_range<Item *>
template void std::_Destroy_range<Item>(Item*, Item*);
