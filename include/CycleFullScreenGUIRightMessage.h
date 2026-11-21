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
    static ClassInfo s_classInfo;
};
}

class CycleFullScreenGUIRightMessage : public Messages::GameMessage {
public:
    CycleFullScreenGUIRightMessage() {}
    CycleFullScreenGUIRightMessage(const CycleFullScreenGUIRightMessage& other) : Messages::GameMessage(other) {}
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static Messages::ClassInfo s_classInfo;
    static void* Create();
};

