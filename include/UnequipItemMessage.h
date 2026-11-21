#pragma once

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
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class UnequipItemMessage : public Messages::GameMessage {
public:
    UnequipItemMessage() : unk4(0) {}
    static void* Create();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~UnequipItemMessage();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    static Messages::ClassInfo s_classInfo;
    int unk4;
};

