long __cdecl wcstol(const wchar_t* s, wchar_t** end, int base);

class String {
public:
    int pad0[1];
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    } u;
    unsigned int size;
    unsigned int res;
    const wchar_t* c_str() const { return res >= 8 ? u.ptr : u.buf; }
    long WideToLongSigned();
};

// FUNCTION: 0x004C0950
long String::WideToLongSigned()
{
    wchar_t* end = (wchar_t*)(c_str() + size);
    return wcstol(c_str(), &end, 0);
}
