namespace std {
struct wstring {
    int pad[7];
    ~wstring();
};
template<class A, class B>
struct pair {
    A first;
    B second;
    ~pair();
};
template<class A, class B>
pair<A, B>::~pair() {}
template class pair<wstring, wstring>;
}
// FUNCTION: 0x005D4B90 std::pair<std::wstring,std::wstring>::~pair
