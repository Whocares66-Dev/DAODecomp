// Candidate for 0x0060A0D0 GUI::StartDraggingMessage::Clone.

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
class StartDraggingMessage : public Messages::Message {
public:
    StartDraggingMessage() : Messages::Message(), unk4(0.0f), unk8(0.0f) {}
    StartDraggingMessage(const StartDraggingMessage& other) : Messages::Message(other), unk4(other.unk4), unk8(other.unk8) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    static void* CreateDefault();
    float unk4;
    float unk8;
};
}

// FUNCTION: 0x0060A0D0
void* GUI::StartDraggingMessage::Clone()
{
    return new StartDraggingMessage(*this);
}
