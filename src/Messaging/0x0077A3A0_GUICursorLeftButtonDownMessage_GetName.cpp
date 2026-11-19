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

class GUICursorLeftButtonDownMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x0077A3A0
void * GUICursorLeftButtonDownMessage::GetName()
{
    static std::wstring s_name(L"GUICursorLeftButtonDownMessage");
    return &s_name;
}
