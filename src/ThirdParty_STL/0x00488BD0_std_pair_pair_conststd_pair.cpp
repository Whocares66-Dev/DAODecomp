namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
};
template<class T> struct list {
    int pad[3];
    list(const list& other);
    ~list();
};
template<class A, class B> struct pair {
    A first;
    B second;
    pair(const pair& other);
    ~pair();
};
}

// FUNCTION: 0x00488BD0 std::pair<std::list<std::wstring>,std::wstring>::pair
std::pair<std::list<std::wstring>, std::wstring>::pair(
    const std::pair<std::list<std::wstring>, std::wstring>& src)
    : first(src.first), second(src.second)
{
}
