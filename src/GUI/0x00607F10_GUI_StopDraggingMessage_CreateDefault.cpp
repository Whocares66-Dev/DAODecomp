// Candidate for 0x00607F10 GUI::StopDraggingMessage::CreateDefault.

void* operator_new(unsigned int size);

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

namespace GUI {
class StopDraggingMessage : public Messages::Message {
public:
    StopDraggingMessage() : Messages::Message() { field_0x4 = 0; }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    unsigned char field_0x4;
    static void* CreateDefault();
};
}

// FUNCTION: 0x00607F10
void* GUI::StopDraggingMessage::CreateDefault()
{
    return new StopDraggingMessage();
}
