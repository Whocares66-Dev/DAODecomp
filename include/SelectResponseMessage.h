#pragma once
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message& other);
    static ClassInfo s_classInfo;
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}
class SelectResponseMessage : public Messages::GameMessage {
public:
    SelectResponseMessage() : unk4(0) {}
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    int unk4;
};
