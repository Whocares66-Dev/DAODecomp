namespace std {
class wstring {
public:
    unsigned rfind(wchar_t c);
    wstring substr(unsigned pos, unsigned count) const;
    wstring(const wstring& other);
    wstring();
};
}

class ECResMan {
public:
    static std::wstring GetFileExtension(std::wstring* path);
};

extern std::wstring g_emptyString;

// FUNCTION: 0x004E6EE0
std::wstring ECResMan::GetFileExtension(std::wstring* path)
{
    volatile unsigned zero = 0;
    int idx = path->rfind(L'.');
    if (idx != -1) {
        return path->substr(idx + 1, -1);
    }
    return g_emptyString;
}
