namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
};
class GameMessage : public Message {
public:
};
}

class DisplayFloatyMessage : public Messages::GameMessage {
public:
    DisplayFloatyMessage();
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

// FUNCTION: 0x00774FE0
DisplayFloatyMessage::DisplayFloatyMessage() : unk4(0)
{
    unk24 = 0;
    colour = 0;
    duration = 0.0f;
}
