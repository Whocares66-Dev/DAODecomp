namespace std {
class wstring {
public:
    ~wstring();
    int pad[8];
};
}

namespace Messages {
class Message {
public:
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    int pad0;
};
class __declspec(novtable) GameMessage : public Message {
public:
};
}

class __declspec(novtable) DisplayFloatyMessage : public Messages::GameMessage {
public:
    std::wstring text;  // +0x08
    unsigned int colour;  // +0x28
    float duration;       // +0x2c
    ~DisplayFloatyMessage();
};

// FUNCTION: 0x0064F970
DisplayFloatyMessage::~DisplayFloatyMessage()
{
}
