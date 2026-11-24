#pragma once
#include "Messages/ClassInfo.h"
using Messages::ClassInfo;


namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    static ClassInfo s_classInfo;
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class SetOfferSeenMessage : public Messages::Message {
public:
    struct GetType {
        static unsigned int s_guard;
    };
    SetOfferSeenMessage() : field4(0) {}
    static ClassInfo s_classInfo;
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static void * Create();
    int field4;
};
