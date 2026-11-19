namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[5];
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
    HideGUIScreenMessage();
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

// FUNCTION: 0x00772E90
HideGUIScreenMessage::HideGUIScreenMessage()
{
}
