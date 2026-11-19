// Candidate for 0x00765630 UnselectPartyMemberMessage::Read.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    static ClassInfo s_classInfo;
};
class GameMessage {
public:
    static ClassInfo s_classInfo;
};
}

// Stream the message is read from: slot 12 (+0x30) takes the field's address.
class MessageStream {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void ReadField(void* field);
};

class UnselectPartyMemberMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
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

// FUNCTION: 0x00765630
void UnselectPartyMemberMessage::Read(void* stream)
{
    ((MessageStream*)stream)->ReadField(&field4);
}
