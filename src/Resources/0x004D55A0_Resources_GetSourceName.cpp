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

struct SourceInfo {
    int unk0;
    std::wstring name;
};

class Resource {
public:
    int pad0[7];
    SourceInfo* source;
};

class Resources {
public:
    Resource* resource;
    std::wstring GetSourceName();
};

// FUNCTION: 0x004D55A0
std::wstring Resources::GetSourceName()
{
    std::wstring result;
    if (resource != 0 && resource->source != 0)
        result = resource->source->name;
    return result;
}
