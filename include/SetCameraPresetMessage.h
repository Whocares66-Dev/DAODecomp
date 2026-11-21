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
class SetCameraPresetMessage : public Messages::Message {
public:
    SetCameraPresetMessage() : Messages::Message() { unk4 = 0; }
    static void* Create();
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    struct GetType { static unsigned int s_guard; };
    static Messages::ClassInfo s_classInfo;
    int unk4;
};

