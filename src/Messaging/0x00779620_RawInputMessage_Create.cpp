void* operator new(unsigned int size);

namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    int unk4;
};
class GameMessage : public Message {
public:
};
}

class RawInputMessage : public Messages::GameMessage {
public:
    RawInputMessage()
    {
        unk4 = 0;
    }
    static void* Create();
    virtual void* GetType();
    virtual void* Clone();
};

// FUNCTION: 0x00779620
void* RawInputMessage::Create()
{
    return new RawInputMessage();
}
