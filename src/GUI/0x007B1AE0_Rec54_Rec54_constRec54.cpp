#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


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
