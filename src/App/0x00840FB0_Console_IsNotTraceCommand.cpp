namespace ECBase {
class ECString {
public:
    bool operator==(unsigned short* text);
};
}

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace std {
class wstring {
public:
    int _Alval;
    union {
        wchar_t _Buf[8];
        wchar_t* _Ptr;
    } _Bx;
    unsigned _Mysize;
    unsigned _Myres;
    ~wstring();
    wstring substr(unsigned pos, unsigned len) const;
    const wchar_t* _Myptr() const { return (8 <= _Myres ? _Bx._Ptr : _Bx._Buf); }
    unsigned size() const { return _Mysize; }
    unsigned length() const { return _Mysize; }
    const wchar_t& operator[](unsigned off) const {
        if (!(off <= _Mysize)) _invalid_parameter_noinfo();
        return _Myptr()[off];
    }
};
}

namespace Console {
class Console {
public:
    static bool __stdcall IsNotTraceCommand(const std::wstring& text);
};
}

// FUNCTION: 0x00840FB0
bool __stdcall Console::Console::IsNotTraceCommand(const std::wstring& text)
{
    unsigned n = text.size();
    unsigned i = 0;
    wchar_t c = text[0];
    while (i < n) {
        if (c != L' ' && c != L'\t' && c != L'\n')
            break;
        ++i;
        if (i <= text.length())
            c = text[i];
        else
            c = 0;
    }
    if (n >= 5) {
        std::wstring s = text.substr(0, 5);
        if (((ECBase::ECString*)&s)->operator==((unsigned short*)L"trace"))
            return false;
    }
    return true;
}
