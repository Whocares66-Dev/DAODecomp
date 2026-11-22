void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring {
public:
    typedef __w64 unsigned size_type;
    unsigned unk0;
    union { wchar_t* ptr; wchar_t buf[8]; } data4;
    size_type mysize;
    size_type myres;
    size_type length() const { return mysize; }
    const wchar_t* _Myptr() const { return 8 <= myres ? data4.ptr : data4.buf; }
    const wchar_t& operator[](size_type i) const {
        if (!(i <= mysize)) _invalid_parameter_noinfo();
        return _Myptr()[i];
    }
};
}
namespace ECBase {
class ECString : public std::wstring {
public:
    __forceinline unsigned GetLength() const { return (unsigned)length(); }
    __forceinline wchar_t CharAt(unsigned i) const {
        if (i <= GetLength()) return std::wstring::operator[](i);
        return 0;
    }
};
}
namespace Graphics {
    bool __cdecl IsValidResourceName(const ECBase::ECString& name);
}

// FUNCTION: 0x004F7AA0
bool __cdecl Graphics::IsValidResourceName(const ECBase::ECString& name)
{
    unsigned length = name.GetLength();
    for (unsigned i = 0; i < length; ++i) {
        unsigned c = name.CharAt(i);
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') ||
              (c >= 'A' && c <= 'Z') || c == '_' || c == '-' ||
              c == '(' || c == ')' || c == '.'))
            return false;
    }
    return true;
}
