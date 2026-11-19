void* operator_new(unsigned int size);

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
};
}

class OpenConsoleMessage : public Messages::GameMessage {
public:
    OpenConsoleMessage(const OpenConsoleMessage& other) : Messages::GameMessage(other) {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x00780040
void * OpenConsoleMessage::Clone()
{
    return new OpenConsoleMessage(*this);
}
