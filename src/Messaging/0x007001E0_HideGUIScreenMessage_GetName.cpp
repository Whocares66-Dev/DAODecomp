// Candidate for 0x007001E0 HideGUIScreenMessage::GetName.

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
    virtual ~GameMessage();
};
}

class HideGUIScreenMessage : public Messages::GameMessage {
public:
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
};

// FUNCTION: 0x007001E0
void* HideGUIScreenMessage::GetName()
{
    static std::wstring s_name(L"HideGUIScreenMessage");
    return &s_name;
}
