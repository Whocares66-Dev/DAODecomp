namespace std {
struct wstring { int pad[7]; ~wstring(); };
template<class T> struct vector { int pad[7]; ~vector(); };
template<class A, class B> struct pair { A first; B second; ~pair(); };
}
namespace ECBase {
struct ECString : std::wstring {};
template<class T> struct ECDynArray : std::vector<T> {};
}
// FUNCTION: 0x006F06E0 std::pair<ECBase::ECString const,ECBase::ECDynArray<ECBase::ECString>>::~pair
std::pair<const ECBase::ECString, ECBase::ECDynArray<ECBase::ECString>>::~pair() {}
