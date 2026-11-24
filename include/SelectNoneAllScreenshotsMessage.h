#pragma once
#include "Messages/ClassInfo.h"

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void vf14(void* stream) {}
    static ClassInfo s_classInfo;
};
}

class SelectNoneAllScreenshotsMessage : public Messages::Message {
public:
    SelectNoneAllScreenshotsMessage() {}
    SelectNoneAllScreenshotsMessage(const SelectNoneAllScreenshotsMessage& other) : Messages::Message(other) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

