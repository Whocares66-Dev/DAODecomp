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

class CharGenSelectLevelupClassMessage : public Messages::GameMessage {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
};

// FUNCTION: 0x00733A30
void* CharGenSelectLevelupClassMessage::GetName()
{
    static std::wstring s_name(L"CharGenSelectLevelupClassMessage");
    return (void*)&s_name;
}
