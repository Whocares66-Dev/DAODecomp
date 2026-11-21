namespace std {
struct wstring {
    wchar_t buffer[8]; int pad[3];
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& s);
    ~wstring();
    wstring& operator=(const wstring& s);
    wstring substr(unsigned pos, unsigned n);
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    bool operator==(const ECString& other);
    void ReplaceAll(ECString* from, ECString* to);
    int Find(const wchar_t* s, int pos);
    std::wstring Left(int n);
    void Assign(const wchar_t* s);
    __forceinline ECString(const wchar_t* s) : std::wstring(s) {}
    __forceinline ECString(const std::wstring& s) : std::wstring(s) {}
};
}

namespace EclipsePrivate {
class CMusicThemeContent_FMOD {
public:
    char pad0[0x4c];
    std::wstring unk4C;        // +0x4C
    std::wstring unk68;        // +0x68
    char pad1[0xbc - 0x84];
    std::wstring unkBC;        // +0xBC
    std::wstring unkD8;        // +0xD8
    std::wstring unkF4;        // +0xF4
    char pad2[0x120 - 0x110];
    int unk120;                // +0x120
    char pad3[0x128 - 0x124];
    int unk128;                // +0x128
    void StopAllEvents(bool flag);
    bool SetTheme(const std::wstring& name, int delay);
};
}

__forceinline void Normalize(std::wstring& copy, const ECBase::ECString& bs, const ECBase::ECString& slash) { ((ECBase::ECString*)&copy)->ReplaceAll((ECBase::ECString*)&bs, (ECBase::ECString*)&slash); }
// FUNCTION: 0x005C0E20
bool EclipsePrivate::CMusicThemeContent_FMOD::SetTheme(const std::wstring& name, int delay)
{
    std::wstring copy(name);
    Normalize(copy, ECBase::ECString(L"\\"), ECBase::ECString(L"/"));
    if (((ECBase::ECString*)&unkF4)->operator==(*(ECBase::ECString*)&copy))
        return true;
    if (((ECBase::ECString*)&unkBC)->operator==(*(ECBase::ECString*)&copy) && unk128 != 1)
        return true;
    int idx = ((ECBase::ECString*)&copy)->Find(L"/", 0);
    if (idx < 0)
        return false;
    unk4C = ((ECBase::ECString*)&copy)->Left(idx);
    unk68 = copy.substr(idx + 1, 0xffffffff);
    ((ECBase::ECString*)&unkD8)->Assign(L"");
    unkF4 = copy;
    if (delay > 0) {
        unk120 = delay;
        unk128 = 9;
    } else {
        StopAllEvents(0);
        unk128 = 2;
        unk120 = 0;
    }
    return true;
}



