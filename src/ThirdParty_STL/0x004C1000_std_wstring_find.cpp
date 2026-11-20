namespace std {
class wstring {
public:
    int pad[5];
    unsigned int mysize;
    unsigned int find(const wchar_t* s, unsigned int pos, unsigned int count) const;
    unsigned int find(wchar_t c, unsigned int pos) const;
};
}

// FUNCTION: 0x004C1000 std::wstring::find
unsigned int std::wstring::find(wchar_t c, unsigned int pos) const {
    if (pos > mysize) {
        return 0xffffffff;
    }
    wchar_t ch = c;
    return find(&ch, pos, 1);
}

