namespace std {
struct wstring {
    int ptr; int size; int cap;
    wchar_t buf[8];
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

struct Stub {
    void* GetAddress_0xC();
};

struct CClientOptions {
    char pad0[0x118];
};

extern CClientOptions* g_ClientOptions;

namespace DateTimeLocalization {
bool __cdecl ReadColumnForTag(const std::wstring& tag, unsigned int columnHash, void* outString);

// FUNCTION: 0x0061FCC0
bool __cdecl ReadColumn(unsigned int columnHash, void* outString)
{
    std::wstring tag(L"");
    if (g_ClientOptions != 0)
    {
        Stub* s = (Stub*)((char*)g_ClientOptions + 0x118);
        tag = *(std::wstring*)s->GetAddress_0xC();
    }
    bool ok = ReadColumnForTag(tag, columnHash, outString);
    if (!ok)
    {
        ok = ReadColumnForTag(L"en-us", columnHash, outString);
    }
    return ok;
}
}
