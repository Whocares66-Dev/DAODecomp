// Candidate for 0x00779910 HideAbilityHeaderMessage::Create.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    GameMessage() : Message() {}
    GameMessage(const GameMessage& other) : Message(other) {}
    static ClassInfo s_classInfo;
};
}

class HideAbilityHeaderMessage : public Messages::GameMessage {
public:
    HideAbilityHeaderMessage() : Messages::GameMessage() {
        field4 = 0;
        field6 = 0;
    }
    HideAbilityHeaderMessage(const HideAbilityHeaderMessage& other) : Messages::GameMessage(other) {
        field4 = other.field4;
        field6 = other.field6;
    }
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static void * Create();
    unsigned short field4;
    unsigned char field6;
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00779910
void * HideAbilityHeaderMessage::Create()
{
    return new HideAbilityHeaderMessage();
}
