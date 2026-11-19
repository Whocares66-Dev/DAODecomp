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
    virtual void Read(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class UnselectPartyMemberMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read(void* stream);
    static Messages::ClassInfo s_classInfo;
    unsigned char field4;
};

// FUNCTION: 0x00765B10
void * UnselectPartyMemberMessage::Clone()
{
    return new UnselectPartyMemberMessage(*this);
}
