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
    virtual void vf14();
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    GameMessage(const GameMessage& other) : Message(other) {}
    GameMessage() {}
    static ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
}

class WorldMapPreTransitionMessage : public Messages::GameMessage {
public:
    WorldMapPreTransitionMessage() {}
    WorldMapPreTransitionMessage(const WorldMapPreTransitionMessage& other) : Messages::GameMessage(other) {}
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static Messages::ClassInfo s_classInfo;
    static Messages::Message* Create();
    struct GetType { static unsigned int s_guard; };
};

