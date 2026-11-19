#include <windows.h>

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

namespace ECBase {
namespace ECString {
void __cdecl Format(void* dest, unsigned short* format, ...);
}
}

class LocString {
public:
    LocString(unsigned int stringId);
    void* GetText();
    int unk0;
    int unk1;
    std::wstring text;
    int unk2;
};

__forceinline unsigned short* FormatOf(void* p)
{
    unsigned int* t = (unsigned int*)p;
    if (t[6] >= 8) {
        return *(unsigned short**)(t + 1);
    }
    return (unsigned short*)(t + 1);
}

class AchData {
public:
    char pad0[0x293c];
    int field293c;
    int field2940;
};

class OnlineFeatures {
public:
    char pad0[0xdd];
    unsigned char field_dd;
    char pad1[0x6d18 - 0xde];
    AchData* field6d18;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class AttrStr {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21(void* text);
    void* GetAddress_0xC();
};

namespace GUI {
class GUICommunityFeatures {
public:
    void UpdateAchievementText();
    char pad0[0xc0];
    AttrStr attr0c0;
};
}

// FUNCTION: 0x006220A0
void GUI::GUICommunityFeatures::UpdateAchievementText()
{
    OnlineFeatures* online = EclipseGame::Get()->GetOnlineFeatures();
    AchData* ach = online->field6d18;
    if (ach != 0) {
        if (EclipseGame::Get()->GetOnlineFeatures()->field_dd == 1) {
            ECBase::ECString::Format(attr0c0.GetAddress_0xC(), FormatOf(LocString(0x610aa).GetText()), ach->field2940, ach->field293c);
            attr0c0.vf9();
            return;
        }
    }
    attr0c0.vf21(LocString(0x610a9).GetText());
}
