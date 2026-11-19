namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
    char data[0x1c];
};
}

class ECFileAccess {
public:
    static bool FindFiles(void* a, const std::wstring& pattern, void* b, void* c);
    static bool FindAllFiles(void* a, void* b, void* c);
};

// FUNCTION: 0x004C9A90
bool ECFileAccess::FindAllFiles(void* a, void* b, void* c) {
    return FindFiles(a, std::wstring(L"*"), b, c);
}
