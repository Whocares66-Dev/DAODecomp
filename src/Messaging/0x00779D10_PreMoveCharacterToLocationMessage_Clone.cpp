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
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    GameMessage() {}
    GameMessage(const GameMessage& other) : Message(other) {}
    static ClassInfo s_classInfo;
};
}

class PreMoveCharacterToLocationMessage : public Messages::GameMessage {
public:
    PreMoveCharacterToLocationMessage() {}
    PreMoveCharacterToLocationMessage(const PreMoveCharacterToLocationMessage& other) : Messages::GameMessage(other) {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00779D10
void * PreMoveCharacterToLocationMessage::Clone()
{
    return new PreMoveCharacterToLocationMessage(*this);
}
