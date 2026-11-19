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
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    GameMessage(const GameMessage& other) : Message(other) {}
    static ClassInfo s_classInfo;
};
}

class MarkAllCodexAsReadMessage : public Messages::GameMessage {
public:
    MarkAllCodexAsReadMessage(const MarkAllCodexAsReadMessage& other) : Messages::GameMessage(other) {}
    virtual void vf18();
    virtual void * GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x0077DEE0
void * MarkAllCodexAsReadMessage::Clone()
{
    return new MarkAllCodexAsReadMessage(*this);
}
