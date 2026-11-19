// Candidate for 0x004B3330 GUI::DialogBoxClosedMessage::Clone.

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
class DialogBoxClosedMessage : public Messages::Message {
public:
    DialogBoxClosedMessage(const DialogBoxClosedMessage& other) : Messages::Message(other) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    static void* CreateDefault();
};
}

void* operator_new(unsigned int size);

// FUNCTION: 0x004B3330
void* GUI::DialogBoxClosedMessage::Clone()
{
    DialogBoxClosedMessage* p = new DialogBoxClosedMessage(*this);
    return p;
}
