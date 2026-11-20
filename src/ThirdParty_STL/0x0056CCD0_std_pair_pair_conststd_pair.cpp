namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
};
template<class A, class B> struct pair {
    int pad[2];
    pair(const pair& other);
    ~pair();
};
}

// std::pair<std::wstring, std::pair<SynchSafePointer, StringMap>> copy constructor.
class OuterPair {
public:
    std::wstring first;
    std::pair<int, int> second;
    OuterPair(const OuterPair& other);
    ~OuterPair();
};

// FUNCTION: 0x0056CCD0
OuterPair::OuterPair(const OuterPair& other)
    : first(other.first), second(other.second)
{
}
