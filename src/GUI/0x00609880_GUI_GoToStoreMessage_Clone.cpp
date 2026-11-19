// Candidate for 0x00609880 GUI::GoToStoreMessage::Clone.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

namespace GUI {
class GoToStoreMessage : public Messages::Message {
public:
    GoToStoreMessage() : Messages::Message() {}
    GoToStoreMessage(const GoToStoreMessage& other) : Messages::Message(other) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    static void* CreateDefault();
};
}

// FUNCTION: 0x00609880
void* GUI::GoToStoreMessage::Clone()
{
    return new GoToStoreMessage(*this);
}
