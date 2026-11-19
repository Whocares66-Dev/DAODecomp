namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class GameMessage {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void* GetName();
};
}

class CharGenAssignAttributeMessage : public Messages::GameMessage {
public:
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
};

// FUNCTION: 0x007FC270
void* CharGenAssignAttributeMessage::GetName()
{
    static std::wstring s_name(L"CharGenAssignAttributeMessage");
    return &s_name;
}
