// Candidate for 0x00729060 PartyBackpackChangedMessage::Clone.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

class PartyBackpackChangedMessage : public Messages::Message {
public:
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
    static void* Create();
};

// FUNCTION: 0x00729060
void* PartyBackpackChangedMessage::Clone()
{
    return new PartyBackpackChangedMessage(*this);
}
