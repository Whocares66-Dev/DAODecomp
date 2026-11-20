namespace std {
struct wstring {
    int unk0;
    wchar_t buf[8];
    int size;
    int res;
    wstring();
    wstring(const wstring&);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class Resource {
public:
    std::wstring name;
};

class Resources {
public:
    Resource* resource;
    bool LockSource();
    bool UnlockSource();
    std::wstring GetName();
};

// FUNCTION: 0x004D57D0
std::wstring Resources::GetName()
{
    std::wstring result;
    if (LockSource())
    {
        result = resource->name;
        UnlockSource();
    }
    return result;
}
