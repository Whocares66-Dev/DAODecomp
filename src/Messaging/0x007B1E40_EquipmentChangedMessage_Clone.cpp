// Candidate for 0x007B1E40 EquipmentChangedMessage::Clone.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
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

class EquipmentChangedMessage : public Messages::Message {
public:
    EquipmentChangedMessage(const EquipmentChangedMessage& other) : Messages::Message(other) {}
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

// FUNCTION: 0x007B1E40
void * EquipmentChangedMessage::Clone()
{
    return new EquipmentChangedMessage(*this);
}
