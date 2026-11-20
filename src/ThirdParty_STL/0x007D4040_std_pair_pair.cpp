namespace std {
struct wstring { int pad[7]; ~wstring(); };
template<class A, class B> struct pair { A first; B second; ~pair(); };
}
namespace Multithreading {
template<class T> struct SynchSafePointer {
    int pad[7];
    void Release();
    ~SynchSafePointer() { Release(); }
};
}
struct RefHandle : Multithreading::SynchSafePointer<int> { ~RefHandle(); };
// FUNCTION: 0x007D4040 std::pair<std::wstring,RefHandle>::~pair
std::pair<std::wstring, RefHandle>::~pair() {}
