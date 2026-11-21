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
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}
class CharGenAssignAttributeMessage : public Messages::GameMessage {
public:
    CharGenAssignAttributeMessage() : field4(0), field8(0), fieldC(0) {}
    CharGenAssignAttributeMessage(const CharGenAssignAttributeMessage& other)
        : Messages::GameMessage(other), field4(other.field4), field8(other.field8), fieldC(other.fieldC) {}
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    int field4;
    int field8;
    int fieldC;
};
