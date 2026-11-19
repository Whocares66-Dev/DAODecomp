// Candidate for 0x005BDE20 EclipsePrivate::CContent::LoadEvent. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
struct wstring {
    wstring& operator=(const wchar_t* s);
};
}

namespace EclipsePrivate {
class CContent {
public:
    int pad0[7];
    std::wstring unk1C;
    bool LoadEvent(const wchar_t* name, int flag, bool wantsCallback);
};
}

// FUNCTION: 0x005BDE20
bool EclipsePrivate::CContent::LoadEvent(const wchar_t* name, int flag, bool wantsCallback)
{
    unk1C = name;
    return false;
}
