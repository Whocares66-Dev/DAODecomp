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
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static ClassInfo s_classInfo;
};
}

class PerformAbilityOnSelectedTargetMessage : public Messages::GameMessage {
public:
    PerformAbilityOnSelectedTargetMessage() {}
    PerformAbilityOnSelectedTargetMessage(const PerformAbilityOnSelectedTargetMessage& other) : Messages::GameMessage(other) {}
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    static Messages::Message* Create();
};

