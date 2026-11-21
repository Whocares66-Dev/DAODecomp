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
    virtual ~Message() {}
    virtual void vf14(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    GameMessage() : Message() {}
    GameMessage(const GameMessage& other) : Message(other) {}
    static ClassInfo s_classInfo;
};
}

class EquipItemMessage : public Messages::GameMessage {
public:
    EquipItemMessage() : Messages::GameMessage()
    {
        field4 = 0;
        field8 = 0;
    }
    EquipItemMessage(const EquipItemMessage& other) : Messages::GameMessage(other)
    {
        field4 = other.field4;
        field8 = other.field8;
    }
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual void vf14(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    int field4;
    int field8;
};

