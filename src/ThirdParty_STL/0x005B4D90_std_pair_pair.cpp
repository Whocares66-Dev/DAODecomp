namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
};

template<class A, class B> struct pair {
    A first;
    B second;
    pair(const A& a, const B& b);
};

template<class A, class B>
pair<A, B>::pair(const A& a, const B& b)
    : first(a), second(b)
{
}
}

// FUNCTION: 0x005B4D90 std::pair<std::wstring,std::wstring>::pair
template std::pair<std::wstring, std::wstring>::pair(
    const std::wstring&, const std::wstring&);
