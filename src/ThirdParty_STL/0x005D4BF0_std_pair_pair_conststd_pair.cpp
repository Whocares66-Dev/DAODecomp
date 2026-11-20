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
template<class A, class B>
pair<A, B>::pair(const pair<A, B>& other)
    : first(other.first), second(other.second)
{
}
}
// FUNCTION: 0x005D4BF0 std::pair<std::wstring,std::wstring>::pair
std::pair<std::wstring, std::wstring>::pair(const std::pair<std::wstring, std::wstring>& other)
    : first(other.first), second(other.second)
{
}
