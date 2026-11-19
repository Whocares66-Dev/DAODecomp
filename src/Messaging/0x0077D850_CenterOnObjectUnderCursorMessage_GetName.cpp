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

class CenterOnObjectUnderCursorMessage : public Messages::GameMessage {
public:
    CenterOnObjectUnderCursorMessage() {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x0077D850
void * CenterOnObjectUnderCursorMessage::GetName()
{
    static std::wstring s_name(L"CenterOnObjectUnderCursorMessage");
    return &s_name;
}
