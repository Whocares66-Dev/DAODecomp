namespace std {
struct wstring {
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
};

// Copy constructor is out of line (declared, its body lives in another file).
template<class A, class B> struct pair {
    A first;
    B second;
    pair(const A& a, const B& b) : first(a), second(b) {}
    pair(const pair& other);
};
}

namespace Multithreading {
struct SynchSafePointer { int pad[1]; };   // size not read; only the inner pair's copy ctor is called
}
struct StringMap { int pad[1]; };

// FUNCTION: 0x0056CB60 std::pair<std::wstring,std::pair<Multithreading::SynchSafePointer<?>,StringMap<?>>>::pair
template class std::pair<std::wstring, std::pair<Multithreading::SynchSafePointer, StringMap> >;
