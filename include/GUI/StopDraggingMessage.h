#pragma once
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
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
class StopDraggingMessage : public Messages::Message {
public:
    StopDraggingMessage() : Messages::Message() { field_0x4 = 0; }
    StopDraggingMessage(const StopDraggingMessage& other) : Messages::Message(other), field_0x4(other.field_0x4) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void Read_UInt(void* stream);
    unsigned char field_0x4;
    static void* CreateDefault();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
}
