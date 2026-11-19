// Candidate for 0x007767D0 AcceptChantersQuestMessage::Create.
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

class AcceptChantersQuestMessage : public Messages::GameMessage {
public:
    AcceptChantersQuestMessage() : field4(0) {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    int field4;
};

// FUNCTION: 0x007767D0
void* AcceptChantersQuestMessage::Create()
{
    return new AcceptChantersQuestMessage();
}
