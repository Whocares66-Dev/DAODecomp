namespace std {
struct wstring {
    int pad0[1];
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    } u;
    unsigned int size;
    unsigned int res;
    void append(unsigned int count, wchar_t ch);
    void FUN_004C0830(unsigned int pos, unsigned int count);
};
}

void __cdecl _invalid_parameter_noinfo();

class ScriptBackend {
public:
    int pad0[1];
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    } u;
    unsigned int size;
    unsigned int res;
    std::wstring* ForScript_StringUpperCase(std::wstring* out);
};

// FUNCTION: 0x004C38E0
std::wstring* ScriptBackend::ForScript_StringUpperCase(std::wstring* out)
{
    if (size <= out->size)
        out->FUN_004C0830(size, 0xffffffff);
    else
        out->append(size - out->size, 0);
    unsigned int i = 0;
    if (size > 0) {
        do {
            if (!(i <= size))
                _invalid_parameter_noinfo();
            const wchar_t* src = res >= 8 ? u.ptr : u.buf;
            wchar_t c = src[i];
            if ((unsigned short)(c - 0x61) <= 0x19)
                c = c - 0x20;
            if (!(i <= out->size))
                _invalid_parameter_noinfo();
            wchar_t* dst = out->res >= 8 ? out->u.ptr : out->u.buf;
            dst[i] = c;
            ++i;
        } while (i < size);
    }
    return out;
}
