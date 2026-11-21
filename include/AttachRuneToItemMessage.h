#pragma once
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    Message(const Message& other);
    static int s_instanceCount;
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}
class AttachRuneToItemMessage : public Messages::GameMessage {
public:
    AttachRuneToItemMessage() : runeItemId(0), slotIndex(0) {}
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
    unsigned int runeItemId;
    unsigned int slotIndex;
    struct GetType { static unsigned int s_guard; };
    static Messages::ClassInfo s_classInfo;
};
