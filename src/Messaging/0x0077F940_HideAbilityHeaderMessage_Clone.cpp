// Candidate for 0x0077F940 HideAbilityHeaderMessage::Clone.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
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
    GameMessage(const GameMessage& other) : Message(other) {}
    static ClassInfo s_classInfo;
};
}

class HideAbilityHeaderMessage : public Messages::GameMessage {
public:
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
    unsigned short field4;
    unsigned char field6;
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x0077F940
void * HideAbilityHeaderMessage::Clone()
{
    return new HideAbilityHeaderMessage(*this);
}
