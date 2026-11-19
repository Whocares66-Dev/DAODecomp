// Candidate for 0x0077D9A0 CenterOnObjectMessage::Clone.

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message() {}
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
};
}

class CenterOnObjectMessage : public Messages::GameMessage {
public:
    CenterOnObjectMessage(const CenterOnObjectMessage& other) : Messages::GameMessage(other) {
        unk4 = other.unk4;
    }
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    int unk4;
};

// FUNCTION: 0x0077D9A0
void* CenterOnObjectMessage::Clone()
{
    return new CenterOnObjectMessage(*this);
}
