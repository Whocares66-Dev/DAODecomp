namespace std {
class wstring {
public:
    wstring(const wstring& other);
    ~wstring();
    int buf[5];
};
}

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* ar);
};
class GameMessage : public Message {
public:
};
}

namespace GUI {
class InvokeCallbackMessage : public Messages::GameMessage {
public:
    InvokeCallbackMessage(const InvokeCallbackMessage& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~InvokeCallbackMessage();
    virtual void Read(void* ar);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    std::wstring name4;
    int pad18[2];
    std::wstring name20;
    int pad34[2];
    std::wstring name3C;
    int pad50[2];
};
}

// FUNCTION: 0x0060C4A0
void* GUI::InvokeCallbackMessage::Clone()
{
    return new InvokeCallbackMessage(*this);
}
