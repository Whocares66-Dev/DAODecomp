#pragma once
#include <new>

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void vf14(void* stream) {}
    static int s_instanceCount;
    static ClassInfo s_classInfo;
};
}

namespace GUI {
class HideConversationGUIMessage : public Messages::Message {
public:
    HideConversationGUIMessage() {}
    HideConversationGUIMessage(const HideConversationGUIMessage& other) : Messages::Message(other) {}
    static Messages::Message* Create();
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};
}


