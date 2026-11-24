#pragma once
#include "Messages/ClassInfo.h"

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
    virtual void vf14(void* stream);
};
}

class OpenTechnicalHelpMessage : public Messages::Message {
public:
    static Messages::ClassInfo s_classInfo;
    static void * Create();
    struct GetType {
        static unsigned int s_guard;
    };
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
};
