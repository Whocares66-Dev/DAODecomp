#pragma once

struct ClassInfoNode {
    void* unk0;
    const void* parent;
};

namespace Messages {
typedef ClassInfoNode ClassInfo;
class Message {
public:
    Message();
    Message(const Message& other);
    static ClassInfo s_classInfo;
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void vf14(void* stream);
};
}

namespace GUI {
class HideJournalGUIMessage : public Messages::Message {
public:
    static Messages::Message* Create();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void* GetName();
    static ClassInfoNode s_classInfo;
};
}
