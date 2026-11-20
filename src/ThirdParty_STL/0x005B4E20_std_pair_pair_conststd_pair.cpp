// Copy constructor of std::pair<std::wstring,std::wstring>: copies first (wstring at +0), then second (wstring at +0x1c).
namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
};
template<class A, class B> struct pair {
    A first;
    B second;
    pair(const pair& other);
    ~pair();
};
}

// FUNCTION: 0x005B4E20 std::pair<std::wstring,std::wstring>::pair
std::pair<std::wstring, std::wstring>::pair(const std::pair<std::wstring, std::wstring>& src)
    : first(src.first), second(src.second)
{
}
