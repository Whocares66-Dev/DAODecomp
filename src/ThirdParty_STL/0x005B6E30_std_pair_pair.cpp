namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
template<class A, class B> class pair {
public:
    A first;
    B second;
    pair();
};
template<class A, class B> pair<A,B>::pair() {}
}
// FUNCTION: 0x005B6E30 std::pair<std::wstring,std::wstring>::pair
 template class std::pair<std::wstring,std::wstring>;
