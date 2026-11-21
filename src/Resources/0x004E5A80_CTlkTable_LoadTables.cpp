// Candidate for 0x004E5A80 CTlkTable::LoadTables.

namespace std {
struct wstring {
    wchar_t buf[14];
    wstring(const wstring& other);
    wstring(const char* text);
    ~wstring();
    wstring operator+(const wstring& rhs) const;
};
}

namespace ECBase {
struct ECString : public std::wstring {
    ECString* Assign(const wchar_t* value);
};
}

namespace ECResMan {
class ResMan {
public:
    bool HasResource(const std::wstring& name);
};
ResMan* __cdecl Manager();
}

class Stub {
public:
    void* GetAddress_0xC();
};

struct ClientOptions {
    int pad[0x118 / 4];
    Stub langOption;
};
extern ClientOptions* g_ClientOptions;

ECBase::ECString __cdecl FUN_004C35F0(const wchar_t* lhs, void* rhs);

class CTlkTable {
public:
    bool LoadFile(const std::wstring& stem, const std::wstring& name, bool female);
    bool LoadTables(const std::wstring& name);
};

// FUNCTION: 0x004E5A80
bool CTlkTable::LoadTables(const std::wstring& name)
{
    std::wstring stem(name);
    ECBase::ECString lang = FUN_004C35F0(L"_", g_ClientOptions->langOption.GetAddress_0xC());

    if (!ECResMan::Manager()->HasResource(stem + lang + ".tlk")) {
        lang.Assign(L"_en-us");
    }

    if (!LoadFile(stem, lang, false)) {
        return false;
    }

    if (ECResMan::Manager()->HasResource(stem + lang + "_f.tlk") != false) {
        LoadFile(stem, lang, true);
    }

    return true;
}
