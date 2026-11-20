inline void* operator new(unsigned int, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
};
template<class A, class B> struct pair {
    A first;
    B second;
    pair(const pair& o) : first(o.first), second(o.second) {}
};
template<class T1, class T2> void _Construct(T1* p, const T2& v) { void* w = p; ::new (w) T1(v); }
}

namespace PlotManager {
struct PlotEntry {
    int a, b, c, d, e, f;
};
}

typedef std::pair<const std::wstring, PlotManager::PlotEntry> PlotPair;

// FUNCTION: 0x0075BDE0 std::_Construct
template void std::_Construct(PlotPair*, const PlotPair&);
