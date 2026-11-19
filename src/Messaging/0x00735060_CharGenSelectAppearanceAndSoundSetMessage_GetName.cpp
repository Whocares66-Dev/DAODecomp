#include <windows.h>

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class GameMessage {
public:
};
}

class CharGenSelectAppearanceAndSoundSetMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual void Read(void *stream);

    int field_0x4;
    int field_0x8;
    std::wstring name;
    int pad[6];
};

// FUNCTION: 0x00735060
void * CharGenSelectAppearanceAndSoundSetMessage::GetName()
{
    static std::wstring s_name(L"CharGenSelectAppearanceAndSoundSetMessage");
    return &s_name;
}
