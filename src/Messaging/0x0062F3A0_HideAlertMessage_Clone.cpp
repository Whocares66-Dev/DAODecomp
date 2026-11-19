// Candidate for 0x0062F3A0 HideAlertMessage::Clone.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message() {}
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

class HideAlertMessage : public Messages::Message {
public:
    HideAlertMessage() {}
    HideAlertMessage(const HideAlertMessage& other) : Messages::Message(other) {
        unk4 = other.unk4;
    }
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    int unk4;
};

// FUNCTION: 0x0062F3A0
void * HideAlertMessage::Clone()
{
    HideAlertMessage* p = new HideAlertMessage(*this);
    return p;
}
