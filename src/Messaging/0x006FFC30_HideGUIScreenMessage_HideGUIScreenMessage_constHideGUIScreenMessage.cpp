// Candidate for 0x006FFC30 HideGUIScreenMessage::HideGUIScreenMessage_copy. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wstring() {}
    wstring(const wstring& other);
    ~wstring() {}
};
}

namespace Messages {
class Message {
public:
    Message(const Message& other);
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
    HideGUIScreenMessage(const HideGUIScreenMessage& other);
    virtual ~HideGUIScreenMessage();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    virtual void vf14();
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    std::wstring screenNameStr;
};

// FUNCTION: 0x006FFC30
HideGUIScreenMessage::HideGUIScreenMessage(const HideGUIScreenMessage& other) : Messages::GameMessage(other), screenNameStr(other.screenNameStr)
{
}
