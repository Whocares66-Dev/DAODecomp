#pragma once
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message& other);
    static ClassInfo s_classInfo;
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}
class HideAlertMessage : public Messages::Message {
public:
    HideAlertMessage() : unk4(0) {}
    HideAlertMessage(const HideAlertMessage& other) : Messages::Message(other) { unk4 = other.unk4; }
    static void* Create();
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    int unk4;
};
