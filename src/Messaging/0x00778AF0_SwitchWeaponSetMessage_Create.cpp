#include <new>

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message() {}
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class SwitchWeaponSetMessage : public Messages::GameMessage {
public:
    SwitchWeaponSetMessage() : Messages::GameMessage() {
        unk4 = 0;
    }
    SwitchWeaponSetMessage(const SwitchWeaponSetMessage& other) : Messages::GameMessage(other) {
        unk4 = other.unk4;
    }
    static void* Create();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void Read_UInt(void* stream);
    static char vftable;
    int unk4;
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00778AF0
void* SwitchWeaponSetMessage::Create()
{
    return new SwitchWeaponSetMessage();
}
