namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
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
    GameMessage();
    static ClassInfo s_classInfo;
};
}

class DisplayContextMenuMessage : public Messages::GameMessage {
public:
    DisplayContextMenuMessage() {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::ClassInfo s_classInfo;
    static DisplayContextMenuMessage * Create();
};

// FUNCTION: 0x007784D0
DisplayContextMenuMessage * DisplayContextMenuMessage::Create()
{
    return new DisplayContextMenuMessage();
}
