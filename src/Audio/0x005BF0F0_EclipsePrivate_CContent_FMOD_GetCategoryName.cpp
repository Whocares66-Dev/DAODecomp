// Candidate for 0x005BF0F0 EclipsePrivate::CContent_FMOD::GetCategoryName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
struct wstring {
    wstring& operator=(const wstring& other);
};
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    int pad0[0x23];
    std::wstring unk8C;
    void GetCategoryName(std::wstring& outName) const;
};
}

// FUNCTION: 0x005BF0F0
void EclipsePrivate::CContent_FMOD::GetCategoryName(std::wstring& outName) const
{
    outName = unk8C;
}
