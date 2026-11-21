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
    virtual void vf14(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    GameMessage() {}
    GameMessage(const GameMessage& other) : Message(other) {}
    static ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
}

class ToggleRunWalkMessage : public Messages::GameMessage {
public:
    ToggleRunWalkMessage() {}
    ToggleRunWalkMessage(const ToggleRunWalkMessage& other) : Messages::GameMessage(other) {}
    virtual void* GetName();
    virtual void vf1C();
    virtual void GetClearColor();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};

