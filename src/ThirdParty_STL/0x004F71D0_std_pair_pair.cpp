// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
namespace std {
struct wstring {
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
};
}

class Resources {
public:
    Resources(const Resources& other);
    void Release();
};

class StringHandlePair {
public:
    std::wstring text;
    Resources res;
    StringHandlePair(const std::wstring& name, const void* handle);
    ~StringHandlePair();
};

// FUNCTION: 0x004F71D0
StringHandlePair::StringHandlePair(const std::wstring& name, const void* handle)
    : text(name), res(*(const Resources*)handle)
{
}
