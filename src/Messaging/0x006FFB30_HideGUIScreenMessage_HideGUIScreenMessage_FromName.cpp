// Candidate for 0x006FFB30 HideGUIScreenMessage::HideGUIScreenMessage_FromName.

namespace std {
class wstring {
public:
    wstring() {}
    ~wstring() {}
    void* wstring_copy(void* source);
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
    HideGUIScreenMessage(void* screenName);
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

// FUNCTION: 0x006FFB30
HideGUIScreenMessage::HideGUIScreenMessage(void* screenName)
{
    screenNameStr.wstring_copy(screenName);
}
