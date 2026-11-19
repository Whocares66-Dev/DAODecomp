// Candidate for 0x005BEFA0 EclipsePrivate::CContent_FMOD::SetSoundDefIndex. Check: python tools/daocheck.py <this file>

namespace std {
struct wstring {
    int pad[7];
    wstring& operator=(const wstring& other);
};
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    int pad0[0x2B];
    std::wstring soundDefName;
    int soundDefIndex;
    void SetSoundDefIndex(int index, const std::wstring& name);
};
}

// FUNCTION: 0x005BEFA0
void EclipsePrivate::CContent_FMOD::SetSoundDefIndex(int index, const std::wstring& name)
{
    soundDefIndex = index;
    soundDefName = name;
}
