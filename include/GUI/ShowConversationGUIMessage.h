#pragma once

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
class ShowConversationGUIMessage : public Messages::Message {
public:
    ShowConversationGUIMessage() : Messages::Message() {}
    ShowConversationGUIMessage(const ShowConversationGUIMessage& other) : Messages::Message(other) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    static Messages::Message* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};
}

