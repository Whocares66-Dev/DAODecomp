// Candidate for 0x004B34F0 OpenTechnicalHelpMessage::Clone.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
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

class OpenTechnicalHelpMessage : public Messages::Message {
public:
    static Messages::ClassInfo s_classInfo;
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};

// FUNCTION: 0x004B34F0
void * OpenTechnicalHelpMessage::Clone()
{
    return new OpenTechnicalHelpMessage(*this);
}
