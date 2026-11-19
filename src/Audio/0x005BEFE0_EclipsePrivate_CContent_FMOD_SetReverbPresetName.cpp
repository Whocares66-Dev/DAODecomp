// Candidate for 0x005BEFE0 EclipsePrivate::CContent_FMOD::SetReverbPresetName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
struct wstring {
    wstring& operator=(const wstring& other);
};
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    int pad0[0x1C];
    std::wstring reverbPresetName;
    void SetReverbPresetName(const std::wstring& name);
};
}

// FUNCTION: 0x005BEFE0
void EclipsePrivate::CContent_FMOD::SetReverbPresetName(const std::wstring& name)
{
    reverbPresetName = name;
}
