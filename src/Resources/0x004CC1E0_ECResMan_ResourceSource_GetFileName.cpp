namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    int FUN_004C10F0(const wchar_t* s, unsigned pos);
    wstring substr(unsigned pos, unsigned count) const;
    int pad[7];
};
}

namespace ECResMan {
class ResourceSource {
public:
    std::wstring GetFileName();
private:
    int pad0[1];
    std::wstring path;
};
}

// FUNCTION: 0x004CC1E0
std::wstring ECResMan::ResourceSource::GetFileName() {
    int pos = path.FUN_004C10F0(L"\\:", 0xffffffff);
    if (pos > 0) {
        return path.substr(pos + 1, 0xffffffff);
    }
    return path;
}
