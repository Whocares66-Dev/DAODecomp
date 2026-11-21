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
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
    static int s_instanceCount;
};
class GameMessage : public Message {
public:
    GameMessage() {}
    GameMessage(const GameMessage& other) : Message(other) {}
    static ClassInfo s_classInfo;
};
}

class PerformAbilityOnTargetUnderCursorMessage : public Messages::GameMessage {
public:
    PerformAbilityOnTargetUnderCursorMessage() {}
    PerformAbilityOnTargetUnderCursorMessage(const PerformAbilityOnTargetUnderCursorMessage& other)
        : Messages::GameMessage(other) {}
    virtual void Read_UInt(void* stream) {}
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
    struct GetType {
        static unsigned int s_guard;
    };
};

