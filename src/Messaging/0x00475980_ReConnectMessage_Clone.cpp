// Candidate for 0x00475980 ReConnectMessage::Clone.

struct ClassInfo {
    int unk0;
    void* parent;
};

void* operator_new(unsigned int size);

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

class ReConnectMessage : public Messages::Message {
public:
    ReConnectMessage() : Messages::Message() {}
    ReConnectMessage(const ReConnectMessage& other) : Messages::Message(other) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static ClassInfo s_classInfo;
};

// FUNCTION: 0x00475980
void * ReConnectMessage::Clone()
{
    return new ReConnectMessage(*this);
}
