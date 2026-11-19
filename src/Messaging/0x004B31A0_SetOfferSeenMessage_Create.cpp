// Candidate for 0x004B31A0 SetOfferSeenMessage::Create.

struct ClassInfo {
    int unk0;
    void* parent;
};

namespace Messages {
class Message {
public:
    Message();
    static ClassInfo s_classInfo;
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class SetOfferSeenMessage : public Messages::Message {
public:
    SetOfferSeenMessage() : field4(0) {}
    static ClassInfo s_classInfo;
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static void * Create();
    int field4;
};

// FUNCTION: 0x004B31A0
void * SetOfferSeenMessage::Create()
{
    return new SetOfferSeenMessage();
}
