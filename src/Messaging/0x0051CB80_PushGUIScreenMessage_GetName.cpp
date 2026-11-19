namespace std {
struct wstring {
    wstring(const wchar_t* text);
    ~wstring();
    int pad[7];
};
}

namespace Messages {
class GameMessage {
public:
};
}

class PushGUIScreenMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~PushGUIScreenMessage();
    virtual void Read_UInt(void* stream);
};

// FUNCTION: 0x0051CB80
void * PushGUIScreenMessage::GetName()
{
    static std::wstring s_name(L"PushGUIScreenMessage");
    return &s_name;
}
