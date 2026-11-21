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
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class CharGenStartAppearanceSceneMessage : public Messages::GameMessage {
public:
    CharGenStartAppearanceSceneMessage() : Messages::GameMessage() {
        field4 = 0;
        field8 = 0;
    }
    CharGenStartAppearanceSceneMessage(const CharGenStartAppearanceSceneMessage& other)
        : Messages::GameMessage(other) {
        field4 = other.field4;
        field8 = other.field8;
    }
    static void* Create(void);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    int field4;
    int field8;
};
