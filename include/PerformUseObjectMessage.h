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
    virtual ~Message() {}
    virtual void vf14(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    GameMessage() : Message() {}
    GameMessage(const GameMessage& other) : Message(other) {}
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static ClassInfo s_classInfo;
};
}
class PerformUseObjectMessage : public Messages::GameMessage {
public:
    PerformUseObjectMessage() : Messages::GameMessage() { field4 = 0; field8 = 0; fieldC = 0; }
    PerformUseObjectMessage(const PerformUseObjectMessage& other);
    static void* Create();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf14(void* stream);
    virtual void* GetName();
    static Messages::ClassInfo s_classInfo;
    int field4;
    int field8;
    int fieldC;
};


