#pragma once
#include <new>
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
    struct GetType { static unsigned int s_guard; };
};
}
class ShowAbilityHeaderMessage : public Messages::GameMessage {
public:
    ShowAbilityHeaderMessage() { unk4 = 0; unk6 = 0; }
    ShowAbilityHeaderMessage(const ShowAbilityHeaderMessage& other)
        : Messages::GameMessage(other) { unk4 = other.unk4; unk6 = other.unk6; }
    static void* Create();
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
    struct GetType { static unsigned int s_guard; };
    unsigned short unk4;
    unsigned char unk6;
};
