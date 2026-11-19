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
    void GetSoundDefIndex(int* index, std::wstring& name);
};
}

// FUNCTION: 0x005BEFC0
void EclipsePrivate::CContent_FMOD::GetSoundDefIndex(int* index, std::wstring& name)
{
    *index = soundDefIndex;
    name = soundDefName;
}
