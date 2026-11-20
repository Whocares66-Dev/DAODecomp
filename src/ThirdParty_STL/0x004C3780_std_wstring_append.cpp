// This is the game's numeric-string overload, absent from VC8 basic_string.
namespace std {
class wstring {
    char pad[28];
public:
    wstring(unsigned long);
    ~wstring() throw();
    wstring& append(const wstring&);
    wstring& append(unsigned long);
};
}
namespace ECBase {
class ECString {
public:
    void FromUnsignedLong(unsigned long, const wchar_t*);
};
}
inline std::wstring::wstring(unsigned long value) {
    ((ECBase::ECString*)this)->FromUnsignedLong(value, 0);
}
// FUNCTION: 0x004C3780
std::wstring& std::wstring::append(unsigned long value) {
    wstring text(value);
    return append(text);
}
