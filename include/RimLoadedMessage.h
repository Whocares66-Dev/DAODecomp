#pragma once
#include <new>
#include "VC8StringOperations.h"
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
class RimLoadedMessage : public Messages::GameMessage {
public:
    RimLoadedMessage();
    RimLoadedMessage(const RimLoadedMessage& other);
    RimLoadedMessage(const std::wstring& name);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~RimLoadedMessage();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    std::wstring unk4;
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
