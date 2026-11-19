// Candidate for 0x004B3220 SetAddInSeenMessage::Create.

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

namespace Messages {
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
}

class SetAddInSeenMessage : public Messages::Message {
public:
    SetAddInSeenMessage() : Messages::Message() {
        unk4 = 0;
    }
    SetAddInSeenMessage(const SetAddInSeenMessage& other) : Messages::Message(other) {
        unk4 = other.unk4;
    }
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static void * Create();
    int unk4;
};

// FUNCTION: 0x004B3220
void * SetAddInSeenMessage::Create()
{
    return new SetAddInSeenMessage();
}
