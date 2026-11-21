#pragma once

namespace Messages {
struct ClassInfo {
    int unk0;
    void* parent;
};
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

namespace GUI {
class ShowJournalGUIMessage : public Messages::Message {
public:
    ShowJournalGUIMessage() {}
    ShowJournalGUIMessage(const ShowJournalGUIMessage& other) : Messages::Message(other) {}
    static Messages::Message * Create();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    virtual void * GetName();
    static Messages::ClassInfo s_classInfo;
};
}

