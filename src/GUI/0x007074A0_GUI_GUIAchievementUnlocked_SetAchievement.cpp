// best attempt, score 4 (0 = match), Claude Haiku 5.5: Score 4, 0 bytes differ (308 bytes, all bytes match). Only the checker's name complaint remains. NAME: 0x004C3420 std::operator+ cannot be right because the original is a thiscall member form (lhs in ecx, out pointer and ".dds" pushed, ret 8), i.e. wstring::operator+, not a free function; declared as a member of std::wstring. Also: 0x004D5890 is library-named Resources::Release but is used as the temp's destructor (~Resources, EH state -1); the real Release is 0x004D5860 with a body. Key to the match: Resources::FindNoWait returns Resources by value (hidden out pointer = temp at E+4, which MSVC places in the incoming arg slot), iconRes = FindNoWait(attr110.GetAddress_0xC(), DAT_00AF0468); with ~Resources() declared gives the EH state stores 2/-1.
// Candidate for 0x007074A0 GUI::GUIAchievementUnlocked::SetAchievement.

extern int DAT_00AF0468;

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
    wstring operator+(const wchar_t* b) const;
};
}

class String {
public:
    std::wstring ToLowerAscii();
};

class Resources {
public:
    ~Resources();
    Resources& operator=(const Resources& other);
    static Resources FindNoWait(void* name, unsigned int mode);
    int unk0;
};

class AttrStr {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void Set(void* v);
    void* GetAddress_0xC();
    int pad[9];
};

class AttrName {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void Set(const std::wstring& v);
    void* GetAddress_0xC();
    int pad[9];
};

class AttrFloat {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void Set(float v);
    int pad[3];
};

namespace GUI {
class GUIAchievementUnlocked {
public:
    int pad0[0xC0 / 4];
    AttrStr attr0C0;
    AttrStr attr0E8;
    AttrName attr110;
    AttrFloat attr138;
    Resources iconRes;
    bool loaded;
    void SetAchievement(void* a, void* b, void* icon, float d);
};
}

// FUNCTION: 0x007074A0
void GUI::GUIAchievementUnlocked::SetAchievement(void* a, void* b, void* icon, float d)
{
    if (!loaded) {
        loaded = true;
        attr0C0.Set(a);
        attr0E8.Set(b);
        attr110.Set(((String*)icon)->ToLowerAscii() + L".dds");
        attr138.Set(d);
        iconRes = Resources::FindNoWait(attr110.GetAddress_0xC(), DAT_00AF0468);
    }
}
