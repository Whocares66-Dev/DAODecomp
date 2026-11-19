// Candidate for 0x004B3950 SetOfferSeenMessage::Clone.

struct ClassInfo {
    int unk0;
    void* parent;
};

namespace Messages {
class Message {
public:
    Message(const Message& other);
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
    static ClassInfo s_classInfo;
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    int field4;
};

// FUNCTION: 0x004B3950
void * SetOfferSeenMessage::Clone()
{
    return new SetOfferSeenMessage(*this);
}
