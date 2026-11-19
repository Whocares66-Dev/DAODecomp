#include <new>

void* operator_new(unsigned int size);

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
};
}

class ShowAbilityHeaderMessage : public Messages::GameMessage {
public:
    ShowAbilityHeaderMessage(const ShowAbilityHeaderMessage& other)
        : Messages::GameMessage(other) {
        unk4 = other.unk4;
        unk6 = other.unk6;
    }
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void*stream);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    unsigned short unk4;
    unsigned char unk6;
};

// FUNCTION: 0x0077FA20
void * ShowAbilityHeaderMessage::Clone()
{
    return new ShowAbilityHeaderMessage(*this);
}
