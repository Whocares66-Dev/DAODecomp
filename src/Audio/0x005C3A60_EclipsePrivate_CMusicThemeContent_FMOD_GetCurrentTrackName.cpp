// Candidate for 0x005C3A60 EclipsePrivate::CMusicThemeContent_FMOD::GetCurrentTrackName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
struct wstring {
    wstring& operator=(const wstring& other);
};
}

namespace EclipsePrivate {
class CMusicThemeContent_FMOD {
public:
    int pad0[0x28];          // +0x00 .. +0x9F
    std::wstring unkA0;      // +0xA0
    bool GetCurrentTrackName(std::wstring* out);
};
}

// FUNCTION: 0x005C3A60
bool EclipsePrivate::CMusicThemeContent_FMOD::GetCurrentTrackName(std::wstring* out)
{
    *out = unkA0;
    return true;
}
