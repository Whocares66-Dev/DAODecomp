// Candidate for 0x0060A200 GUI::StopDraggingMessage::Clone.

void* operator_new(unsigned int size);

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    Message(const Message& other);
    static ClassInfo s_classInfo;
};
}

namespace GUI {
class StopDraggingMessage : public Messages::Message {
public:
    StopDraggingMessage(const StopDraggingMessage& other) : Messages::Message(other), field_0x4(other.field_0x4) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void Read_UInt(void* stream);
    unsigned char field_0x4;
};
}

// FUNCTION: 0x0060A200
void* GUI::StopDraggingMessage::Clone()
{
    return new StopDraggingMessage(*this);
}
