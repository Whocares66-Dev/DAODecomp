namespace std {
class wstring {
public:
    unsigned int rfind(const wchar_t* s, unsigned int pos, unsigned int count) const;
    unsigned int rfind(wchar_t c);
};
}
// FUNCTION: 0x004C1070 std::wstring::rfind
unsigned int std::wstring::rfind(wchar_t c) {
    wchar_t ch = c;
    return rfind(&ch, 0xffffffff, 1);
}
