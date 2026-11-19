namespace std {
class wstring {
public:
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
};
}

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
};
class __declspec(novtable) GameMessage : public Message {
public:
};
}

class DisplayFloatyMessage : public Messages::GameMessage {
public:
    DisplayFloatyMessage(const DisplayFloatyMessage& other);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~DisplayFloatyMessage();
    virtual void Read(void* stream);
    int unk4;             // +0x04
    std::wstring text;    // +0x08
    int unk24;            // +0x24
    unsigned int colour;  // +0x28
    float duration;       // +0x2c
};

// FUNCTION: 0x0064F740
DisplayFloatyMessage::DisplayFloatyMessage(const DisplayFloatyMessage& other)
    : Messages::GameMessage(other), unk4(other.unk4), text(other.text)
{
    unk24 = other.unk24;
    colour = other.colour;
    duration = other.duration;
}
