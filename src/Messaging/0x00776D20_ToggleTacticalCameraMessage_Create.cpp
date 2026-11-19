// Candidate for 0x00776D20 ToggleTacticalCameraMessage::Create.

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
};
class GameMessage : public Message {
public:
};
}

class ToggleTacticalCameraMessage : public Messages::GameMessage {
public:
    ToggleTacticalCameraMessage() {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static void * Create();
};

// FUNCTION: 0x00776D20
void * ToggleTacticalCameraMessage::Create()
{
    return new ToggleTacticalCameraMessage();
}
