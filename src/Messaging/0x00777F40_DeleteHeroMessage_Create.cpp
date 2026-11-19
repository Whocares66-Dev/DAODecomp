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
    virtual ~Message() {}
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class DeleteHeroMessage : public Messages::GameMessage {
public:
    DeleteHeroMessage() : field_0x4(0) {}
    DeleteHeroMessage(const DeleteHeroMessage& other);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static Messages::ClassInfo s_classInfo;
    static void * Create(void);
    int field_0x4;
};

// FUNCTION: 0x00777F40
void * DeleteHeroMessage::Create(void)
{
    return new DeleteHeroMessage();
}
