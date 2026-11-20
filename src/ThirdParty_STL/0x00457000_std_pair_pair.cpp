namespace std {
struct wstring { int pad[7]; ~wstring(); };
template<class A, class B> struct pair { A first; B second; ~pair(); };
}
namespace General {
struct SafePointer { int pad[7]; void Release(); ~SafePointer() { Release(); } };
}
// FUNCTION: 0x00457000 std::pair<std::wstring const,General::SafePointer>::~pair
std::pair<const std::wstring, General::SafePointer>::~pair() {}
