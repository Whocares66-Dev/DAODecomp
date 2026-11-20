#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring& operator=(const wstring& other);
};
}

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

class Core {
public:
    template<class T> T* VectorAtOrEmpty(unsigned int index);
};

namespace GUI {
class CharGenMorphConfig {
public:
    static void* __cdecl Get();
};

class GUIPaperdoll {
public:
    void SetBeard(float value);
    int GetHeroRaceGenderIndex();
    void QueueMorphUpdate();
private:
    char pad0[0x1E4];
    char* field_0x1E4;
    char pad1[0x2A0 - 0x1E8];
    float field_0x2A0;
};
}

static __forceinline unsigned int ToIdx(float f)
{
    return (unsigned int)f;
}

// FUNCTION: 0x008055C0
void GUI::GUIPaperdoll::SetBeard(float value)
{
    field_0x2A0 = value;
    unsigned int idx = ToIdx(field_0x2A0);
    int hr = GetHeroRaceGenderIndex();
    char* cfg = (char*)CharGenMorphConfig::Get();
    char* ent = cfg + (hr + 0x13) * 0x10;
    int begin = *(int*)(ent + 4);
    if (begin != 0) {
        int diff = *(int*)(ent + 8) - begin;
        if (diff / 28 != 0) {
            hr = GetHeroRaceGenderIndex();
            cfg = (char*)CharGenMorphConfig::Get();
            ((Core*)field_0x1E4)->VectorAtOrEmpty<std::wstring>(3)->operator=(
                *((Core*)(cfg + (hr + 0x13) * 0x10))->VectorAtOrEmpty<std::wstring>(idx));
            QueueMorphUpdate();
            return;
        }
    }
    ((ECBase::ECString*)((Core*)field_0x1E4)->VectorAtOrEmpty<std::wstring>(3))->Assign(L"");
    QueueMorphUpdate();
}
