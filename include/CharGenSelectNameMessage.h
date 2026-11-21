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
class CharGenSelectNameMessage : public Messages::GameMessage {
public:
    CharGenSelectNameMessage() : Messages::GameMessage() { data4 = 0; }
    CharGenSelectNameMessage(const CharGenSelectNameMessage& other) : Messages::GameMessage(other), data4(other.data4) {}
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    struct GetType { static unsigned int s_guard; };
    int data4;
    static void* Create();
    static Messages::ClassInfo s_classInfo;
};
