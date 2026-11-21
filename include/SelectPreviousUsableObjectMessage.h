#pragma once
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
class Message {
public:
    static ClassInfo s_classInfo;
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
    GameMessage(const GameMessage& other) : Message(other) {}
    GameMessage() {}
    void* GetType();
    struct GetType { static unsigned int s_guard; };
};
}
class SelectPreviousUsableObjectMessage : public Messages::GameMessage {
public:
    SelectPreviousUsableObjectMessage() {}
    SelectPreviousUsableObjectMessage(const SelectPreviousUsableObjectMessage& other) : Messages::GameMessage(other) {}
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};

