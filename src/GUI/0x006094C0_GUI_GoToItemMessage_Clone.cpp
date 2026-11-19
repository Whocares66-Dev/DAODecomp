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
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

namespace GUI {
class GoToItemMessage : public Messages::Message {
public:
    GoToItemMessage(const GoToItemMessage& other) : Messages::Message(other) {
        field4 = other.field4;
    }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void Read_UInt(void* stream);
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
    int field4;
};
}

// FUNCTION: 0x006094C0
void* GUI::GoToItemMessage::Clone()
{
    GoToItemMessage* result = 0;
    result = new GoToItemMessage(*this);
    return result;
}
