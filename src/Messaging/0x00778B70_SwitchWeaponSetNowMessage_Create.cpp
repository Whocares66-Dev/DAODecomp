namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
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

class SwitchWeaponSetNowMessage : public Messages::GameMessage {
public:
    SwitchWeaponSetNowMessage() : Messages::GameMessage() {
        field4 = 0;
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

// FUNCTION: 0x00778B70
void* __cdecl SwitchWeaponSetNowMessage_Create()
{
    return new SwitchWeaponSetNowMessage();
}
