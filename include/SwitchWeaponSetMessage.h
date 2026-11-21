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
    virtual ~Message() {}
    virtual void vf14(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}
class SwitchWeaponSetMessage : public Messages::GameMessage {
public:
    SwitchWeaponSetMessage() : Messages::GameMessage() { unk4 = 0; }
    SwitchWeaponSetMessage(const SwitchWeaponSetMessage& other) : Messages::GameMessage(other) { unk4 = other.unk4; }
    static void* Create();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf14(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    struct GetType { static unsigned int s_guard; };
    static Messages::ClassInfo s_classInfo;
    int unk4;
};
