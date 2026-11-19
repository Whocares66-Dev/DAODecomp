// Candidate for 0x00779FB0 ToggleTacticalCameraMessage::Clone.

void* operator_new(unsigned int size);

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    Message(const Message& other);
};
class GameMessage : public Message {
public:
};
}

class ToggleTacticalCameraMessage : public Messages::GameMessage {
public:
    ToggleTacticalCameraMessage(const ToggleTacticalCameraMessage& other) : Messages::GameMessage(other) {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x00779FB0
void * ToggleTacticalCameraMessage::Clone()
{
    return new ToggleTacticalCameraMessage(*this);
}
