#pragma once
#include <windows.h>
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
    struct GetType { static unsigned int s_guard; };
};
}
class RequestTargetMessage : public Messages::GameMessage {
public:
    __forceinline RequestTargetMessage() { unk4 = 0; unk8 = 0; }
    __forceinline RequestTargetMessage(const RequestTargetMessage& other) : Messages::GameMessage(other) {
        unk4 = other.unk4;
        unk8 = other.unk8;
    }
    int unk4;
    int unk8;
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf14(void* stream);
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};


