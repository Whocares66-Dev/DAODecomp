namespace std {
class wstring {
public:
    wstring(const wstring& other);
    ~wstring();
    int pad[4];
};
}

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

namespace GUI {
class GoToCodexMessage : public Messages::Message {
public:
    GoToCodexMessage(const GoToCodexMessage& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual ~GoToCodexMessage();
    virtual void Read_UInt(void* ar);
    virtual void* GetName();
    std::wstring text;
    int unk14[3];
};
}

// FUNCTION: 0x00609240
void* GUI::GoToCodexMessage::Clone()
{
    return new GoToCodexMessage(*this);
}
