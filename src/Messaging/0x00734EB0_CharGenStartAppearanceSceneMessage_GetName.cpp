namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class GameMessage {
public:
};
}

class CharGenStartAppearanceSceneMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
};

// FUNCTION: 0x00734EB0
void* CharGenStartAppearanceSceneMessage::GetName()
{
    static std::wstring s_name(L"CharGenStartAppearanceSceneMessage");
    return &s_name;
}
