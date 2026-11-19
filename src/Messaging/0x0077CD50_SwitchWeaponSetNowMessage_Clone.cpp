namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
};
class GameMessage : public Message {
public:
};
}

class SwitchWeaponSetNowMessage : public Messages::GameMessage {
public:
    SwitchWeaponSetNowMessage(const SwitchWeaponSetNowMessage& other) : Messages::GameMessage(other) {
        field4 = other.field4;
    }
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~SwitchWeaponSetNowMessage();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    void* field4;
};

// FUNCTION: 0x0077CD50
void* SwitchWeaponSetNowMessage::Clone()
{
    return new SwitchWeaponSetNowMessage(*this);
}
