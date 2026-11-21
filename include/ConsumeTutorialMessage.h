#pragma once
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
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
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}
class ConsumeTutorialMessage : public Messages::GameMessage {
public:
    ConsumeTutorialMessage() { flag4 = 0; }
    ConsumeTutorialMessage(const ConsumeTutorialMessage& other) : Messages::GameMessage(other) { flag4 = other.flag4; }
    static void* Create();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    unsigned char flag4;
    static Messages::ClassInfo s_classInfo;
};
