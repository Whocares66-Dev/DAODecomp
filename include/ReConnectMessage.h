#pragma once
#include "Messages/ClassInfo.h"
using Messages::ClassInfo;


namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}
class ReConnectMessage : public Messages::Message {
public:
    virtual void * GetType();  // override slot 0, matched, 0x004744B0
    virtual void * Clone();  // override slot 1, matched, 0x00475980
    virtual void * InitType();  // override slot 2, matched, 0x004744E0
    virtual void Read_UInt(void* stream) {}
    virtual void * GetName();  // new slot 6, matched, 0x004759F0
    static void* Create();
    static ClassInfo s_classInfo;
    ReConnectMessage() : Messages::Message() {}
    ReConnectMessage(const ReConnectMessage& other) : Messages::Message(other) {}
    struct GetType {
        static unsigned int s_guard;
    };
};


