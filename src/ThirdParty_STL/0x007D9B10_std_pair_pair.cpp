namespace std {
struct wstring {
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
};
}

class FollowerAniHackEntry {
public:
    FollowerAniHackEntry(const FollowerAniHackEntry& other);
    void Release();
};

class StringHandlePair {
public:
    std::wstring text;
    FollowerAniHackEntry res;
    StringHandlePair(const std::wstring& name, const void* handle);
    ~StringHandlePair();
};

// FUNCTION: 0x007D9B10
StringHandlePair::StringHandlePair(const std::wstring& name, const void* handle)
    : text(name), res(*(const FollowerAniHackEntry*)handle)
{
}
