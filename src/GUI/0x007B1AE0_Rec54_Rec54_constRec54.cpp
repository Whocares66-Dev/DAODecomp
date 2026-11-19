namespace std {
class wstring {
public:
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
};
}

class Rec54 {
public:
    Rec54(const Rec54& src);
    std::wstring a;
    std::wstring b;
    std::wstring c;
};

// FUNCTION: 0x007B1AE0
Rec54::Rec54(const Rec54& src) : a(src.a), b(src.b), c(src.c) {
}
