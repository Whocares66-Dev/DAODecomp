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
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void vf14();
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    GameMessage() {}
    GameMessage(const GameMessage& other) : Message(other) {}
    static Message* Create();
    static ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
}

class ActivateAnalogTargetModeMessage : public Messages::GameMessage {
public:
    ActivateAnalogTargetModeMessage() {}
    ActivateAnalogTargetModeMessage(const ActivateAnalogTargetModeMessage& other) : Messages::GameMessage(other) {}
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void* GetName();
    virtual void vf1C();
    virtual void GetClearColor();
    virtual void vf24();
    virtual void vf28();
    static Messages::Message* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};

