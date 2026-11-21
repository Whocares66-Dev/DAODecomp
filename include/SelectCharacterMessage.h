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
    int field_4;
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
}
class SelectCharacterMessage : public Messages::GameMessage {
public:
    SelectCharacterMessage() { field_4 = 0; }
    SelectCharacterMessage(const SelectCharacterMessage& other) : Messages::GameMessage(other) { field_4 = other.field_4; }
    static void* Create();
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
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};

