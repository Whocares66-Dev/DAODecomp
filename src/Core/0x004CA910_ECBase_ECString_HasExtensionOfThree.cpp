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
        if (i > GetLength()) return 0;
        return std::wstring::operator[](i);
    }
    static int __stdcall HasExtensionOfThree(const ECString* self);
};
}
// FUNCTION: 0x004CA910
int __stdcall ECBase::ECString::HasExtensionOfThree(const ECString* self) {
    if (self->GetLength() > 4) {
        unsigned idx = self->GetLength() - 4;
        if (self->CharAt(idx) == L'.') return 1;
    }
    return 0;
}
