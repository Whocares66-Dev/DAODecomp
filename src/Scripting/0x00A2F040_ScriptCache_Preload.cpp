namespace std {
class wstring {
public:
    int unk0;
    wchar_t buf[8];
    int length;
    unsigned capacity;
    wstring();
    ~wstring();
    __forceinline wchar_t* chars() { return capacity >= 8 ? *(wchar_t**)buf : buf; }
};
}

namespace ECBase {
namespace ECString {
void __cdecl Format(void* dest, unsigned short* format, ...);
}
template <class T>
struct ECDynArray {
    int pad0[4];
};
}

class Resources {
public:
    void* resource;
    ~Resources();
    void Release();
    static Resources FindNoWait(void* name, unsigned int mode);
};

extern unsigned int DAT_00AF0468;

class ScriptCache {
public:
    ECBase::ECDynArray<unsigned int> preloaded;
    std::wstring extension;
    void FUN_005ABD70(Resources* r);
    void Preload(std::wstring* name);
};

// FUNCTION: 0x00A2F040
void ScriptCache::Preload(std::wstring* name)
{
    std::wstring tmp;
    wchar_t* ext = extension.chars();
    wchar_t* nm = name->chars();
    ECBase::ECString::Format(&tmp, (unsigned short*)L"%ls%ls", nm, ext);
    Resources res = Resources::FindNoWait(&tmp, DAT_00AF0468);
    if (res.resource != 0)
    {
        FUN_005ABD70(&res);
    }
}
