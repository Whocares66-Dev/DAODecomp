// Standard-library function: VC8 basic_string<wchar_t>::find(const basic_string& _Right, size_type _Off):
// returns npos when _Off is past the end, else searches _Right's characters from _Off.
namespace std {
class wstring {
public:
    int alval;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } bx;
    unsigned int mysize;
    unsigned int myres;
    unsigned int find(const wchar_t* s, unsigned int pos, unsigned int count) const;
    unsigned int find(const wstring& right, unsigned int pos) const;
    const wchar_t* _Myptr() const { return 8 <= myres ? bx.ptr : bx.buf; }
};
}

// FUNCTION: 0x004C0F70 std::wstring::find
unsigned int std::wstring::find(const wstring& right, unsigned int pos) const {
    if (pos > mysize) {
        return 0xffffffff;
    }
    unsigned int count = right.mysize;
    return find(right._Myptr(), pos, count);
}
