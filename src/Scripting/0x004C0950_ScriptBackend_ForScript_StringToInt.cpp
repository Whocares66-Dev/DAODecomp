long _wcstol(const wchar_t* s, wchar_t** end, int base);

class ScriptBackend {
public:
    int pad0[1];
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    } u;
    unsigned int size;
    unsigned int res;
    const wchar_t* c_str() const { return res >= 8 ? u.ptr : u.buf; }
    void ForScript_StringToInt();
};

// FUNCTION: 0x004C0950
void ScriptBackend::ForScript_StringToInt()
{
    wchar_t* end = (wchar_t*)(c_str() + size);
    _wcstol(c_str(), &end, 0);
}
